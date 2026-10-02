#include "trillion/security/NativeSandboxBackend.hpp"

#if defined(_WIN32)

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <aclapi.h>
#include <userenv.h>

#include <cctype>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <filesystem>
#include <mutex>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace trillion::security {
namespace {

constexpr SIZE_T kDefaultMemoryBytes =
    static_cast<SIZE_T>(256ULL * 1024ULL * 1024ULL);
constexpr LONGLONG kDefaultCpu100Ns = 30LL * 10'000'000LL;

std::wstring widen(const std::string& text) {
    if (text.empty()) {
        return {};
    }

    const int size = MultiByteToWideChar(
        CP_UTF8,
        MB_ERR_INVALID_CHARS,
        text.data(),
        static_cast<int>(text.size()),
        nullptr,
        0);
    if (size <= 0) {
        return {};
    }

    std::wstring result(static_cast<std::size_t>(size), L'\0');
    if (MultiByteToWideChar(
            CP_UTF8,
            MB_ERR_INVALID_CHARS,
            text.data(),
            static_cast<int>(text.size()),
            result.data(),
            size) != size) {
        return {};
    }
    return result;
}

std::wstring profileNameFor(const std::string& workloadId) {
    std::string clean;
    clean.reserve(workloadId.size());
    for (const unsigned char ch : workloadId) {
        if (std::isalnum(ch) != 0 || ch == '.' || ch == '-' || ch == '_') {
            clean.push_back(static_cast<char>(ch));
        } else {
            clean.push_back('_');
        }
    }

    constexpr std::size_t kMaxSuffix = 45;
    if (clean.size() > kMaxSuffix) {
        clean.resize(kMaxSuffix);
    }
    return widen("Trillion." + clean);
}

bool createOrDeriveProfile(const std::wstring& profileName, PSID* sid) {
    *sid = nullptr;

    HRESULT result = CreateAppContainerProfile(
        profileName.c_str(),
        L"Trillion Sandbox",
        L"TrillionEngine isolated workload",
        nullptr,
        0,
        sid);

    if (result == HRESULT_FROM_WIN32(ERROR_ALREADY_EXISTS)) {
        result = DeriveAppContainerSidFromAppContainerName(
            profileName.c_str(),
            sid);
    }
    return SUCCEEDED(result) && *sid != nullptr;
}

struct PathGrant {
    std::wstring path;
    PSECURITY_DESCRIPTOR originalDescriptor{nullptr};
    PACL originalDacl{nullptr};
};

bool grantPath(
    const std::wstring& path,
    PSID appContainerSid,
    ACCESS_MASK permissions,
    DWORD inheritance,
    PathGrant& grant) {
    PSECURITY_DESCRIPTOR descriptor = nullptr;
    PACL oldDacl = nullptr;

    const DWORD readResult = GetNamedSecurityInfoW(
        const_cast<LPWSTR>(path.c_str()),
        SE_FILE_OBJECT,
        DACL_SECURITY_INFORMATION,
        nullptr,
        nullptr,
        &oldDacl,
        nullptr,
        &descriptor);
    if (readResult != ERROR_SUCCESS) {
        return false;
    }

    EXPLICIT_ACCESSW access{};
    access.grfAccessPermissions = permissions;
    access.grfAccessMode = GRANT_ACCESS;
    access.grfInheritance = inheritance;
    access.Trustee.TrusteeForm = TRUSTEE_IS_SID;
    access.Trustee.TrusteeType = TRUSTEE_IS_UNKNOWN;
    access.Trustee.ptstrName = static_cast<LPWSTR>(appContainerSid);

    PACL newDacl = nullptr;
    const DWORD aclResult = SetEntriesInAclW(
        1,
        &access,
        oldDacl,
        &newDacl);
    if (aclResult != ERROR_SUCCESS) {
        LocalFree(descriptor);
        return false;
    }

    const DWORD writeResult = SetNamedSecurityInfoW(
        const_cast<LPWSTR>(path.c_str()),
        SE_FILE_OBJECT,
        DACL_SECURITY_INFORMATION,
        nullptr,
        nullptr,
        newDacl,
        nullptr);
    LocalFree(newDacl);

    if (writeResult != ERROR_SUCCESS) {
        LocalFree(descriptor);
        return false;
    }

    grant.path = path;
    grant.originalDescriptor = descriptor;
    grant.originalDacl = oldDacl;
    return true;
}

void restoreGrant(PathGrant& grant) {
    if (grant.originalDescriptor == nullptr || grant.path.empty()) {
        return;
    }

    (void)SetNamedSecurityInfoW(
        grant.path.data(),
        SE_FILE_OBJECT,
        DACL_SECURITY_INFORMATION,
        nullptr,
        nullptr,
        grant.originalDacl,
        nullptr);

    LocalFree(grant.originalDescriptor);
    grant.originalDescriptor = nullptr;
    grant.originalDacl = nullptr;
}

void restoreAll(std::vector<PathGrant>& grants) {
    for (auto& grant : grants) {
        restoreGrant(grant);
    }
}

struct ProcessRecord {
    HANDLE process{nullptr};
    HANDLE job{nullptr};
    std::wstring profileName;
    std::vector<PathGrant> grants;
};

void cleanupRecord(ProcessRecord& record) {
    if (record.job != nullptr) {
        (void)TerminateJobObject(record.job, 1);
    }
    if (record.process != nullptr) {
        (void)WaitForSingleObject(record.process, 5000);
        CloseHandle(record.process);
        record.process = nullptr;
    }
    if (record.job != nullptr) {
        CloseHandle(record.job);
        record.job = nullptr;
    }

    restoreAll(record.grants);

    if (!record.profileName.empty()) {
        (void)DeleteAppContainerProfile(record.profileName.c_str());
    }
}

class WindowsSandboxBackend final : public SandboxBackend {
public:
    ~WindowsSandboxBackend() override {
        std::lock_guard<std::mutex> lock(mutex_);
        for (auto& [id, record] : processes_) {
            (void)id;
            cleanupRecord(record);
        }
    }

    [[nodiscard]] std::string name() const override {
        return "trillion-windows-native";
    }

    [[nodiscard]] IsolationCapabilities capabilities() const override {
        return IsolationCapabilities{{
            IsolationControl::ProcessBoundary,
            IsolationControl::MemoryIsolation,
            IsolationControl::FilesystemDenyByDefault,
            IsolationControl::EnvironmentScrubbed,
            IsolationControl::SecretInheritanceBlocked,
            IsolationControl::ChildProcessRestricted,
            IsolationControl::CpuQuota,
            IsolationControl::MemoryQuota,
            IsolationControl::CrashContainment,
            IsolationControl::RestartableWorkload
        }};
    }

    [[nodiscard]] bool launch(const WorkloadSpec& workload) override {
        if (workload.workloadId.empty() ||
            workload.executable.empty() ||
            !workload.sandboxRoot.valid() ||
            workload.sandboxRoot.scope() != BrokeredPathScope::MutableRoot ||
            !workload.sandboxRoot.matchesCurrentObject()) {
            return false;
        }

        {
            std::lock_guard<std::mutex> lock(mutex_);
            if (processes_.contains(workload.workloadId)) {
                return false;
            }
        }

        std::error_code error;
        const auto rootPath =
            std::filesystem::weakly_canonical(
                workload.sandboxRoot.path(),
                error);
        if (error ||
            rootPath != workload.sandboxRoot.path() ||
            !std::filesystem::is_directory(rootPath, error) ||
            error) {
            return false;
        }

        const auto executablePath =
            std::filesystem::absolute(workload.executable, error)
                .lexically_normal();
        if (error || !std::filesystem::is_regular_file(executablePath, error)) {
            return false;
        }

        const std::wstring executable = executablePath.wstring();
        const std::wstring root = rootPath.wstring();
        const std::wstring profileName = profileNameFor(workload.workloadId);
        if (executable.empty() || root.empty() || profileName.empty()) {
            return false;
        }

        PSID appContainerSid = nullptr;
        if (!createOrDeriveProfile(profileName, &appContainerSid)) {
            return false;
        }

        std::vector<PathGrant> grants;
        grants.reserve(3 + workload.readOnlyPaths.size());

        PathGrant rootGrant;
        if (!grantPath(
                root,
                appContainerSid,
                FILE_GENERIC_READ |
                    FILE_GENERIC_WRITE |
                    FILE_GENERIC_EXECUTE |
                    DELETE,
                SUB_CONTAINERS_AND_OBJECTS_INHERIT,
                rootGrant)) {
            (void)DeleteAppContainerProfile(profileName.c_str());
            FreeSid(appContainerSid);
            return false;
        }
        grants.push_back(std::move(rootGrant));

        PathGrant runtimeGrant;
        if (!grantPath(
                executablePath.parent_path().wstring(),
                appContainerSid,
                FILE_GENERIC_READ | FILE_GENERIC_EXECUTE,
                SUB_CONTAINERS_AND_OBJECTS_INHERIT,
                runtimeGrant)) {
            restoreAll(grants);
            (void)DeleteAppContainerProfile(profileName.c_str());
            FreeSid(appContainerSid);
            return false;
        }
        grants.push_back(std::move(runtimeGrant));

        PathGrant executableGrant;
        if (!grantPath(
                executable,
                appContainerSid,
                FILE_GENERIC_READ | FILE_GENERIC_EXECUTE,
                NO_INHERITANCE,
                executableGrant)) {
            restoreAll(grants);
            (void)DeleteAppContainerProfile(profileName.c_str());
            FreeSid(appContainerSid);
            return false;
        }
        grants.push_back(std::move(executableGrant));

        for (const auto& readOnlyPath : workload.readOnlyPaths) {
            if (!readOnlyPath.valid() ||
                readOnlyPath.scope() != BrokeredPathScope::ReadOnly ||
                !readOnlyPath.matchesCurrentObject()) {
                restoreAll(grants);
                (void)DeleteAppContainerProfile(profileName.c_str());
                FreeSid(appContainerSid);
                return false;
            }

            const auto path =
                std::filesystem::weakly_canonical(
                    readOnlyPath.path(),
                    error);
            if (error ||
                path != readOnlyPath.path() ||
                !std::filesystem::exists(path, error) ||
                error) {
                restoreAll(grants);
                (void)DeleteAppContainerProfile(profileName.c_str());
                FreeSid(appContainerSid);
                return false;
            }

            const bool isRegularFile =
                std::filesystem::is_regular_file(path, error);
            if (error || !isRegularFile) {
                restoreAll(grants);
                (void)DeleteAppContainerProfile(profileName.c_str());
                FreeSid(appContainerSid);
                return false;
            }

            PathGrant grant;
            if (!grantPath(
                    path.wstring(),
                    appContainerSid,
                    FILE_GENERIC_READ | FILE_GENERIC_EXECUTE,
                    NO_INHERITANCE,
                    grant)) {
                restoreAll(grants);
                FreeSid(appContainerSid);
                return false;
            }
            grants.push_back(std::move(grant));
        }

        HANDLE job = CreateJobObjectW(nullptr, nullptr);
        if (job == nullptr) {
            restoreAll(grants);
            (void)DeleteAppContainerProfile(profileName.c_str());
            FreeSid(appContainerSid);
            return false;
        }

        JOBOBJECT_EXTENDED_LIMIT_INFORMATION limits{};
        limits.BasicLimitInformation.LimitFlags =
            JOB_OBJECT_LIMIT_KILL_ON_JOB_CLOSE |
            JOB_OBJECT_LIMIT_ACTIVE_PROCESS |
            JOB_OBJECT_LIMIT_PROCESS_TIME |
            JOB_OBJECT_LIMIT_PROCESS_MEMORY |
            JOB_OBJECT_LIMIT_JOB_MEMORY;
        limits.BasicLimitInformation.ActiveProcessLimit = 1;
        limits.BasicLimitInformation.PerProcessUserTimeLimit.QuadPart =
            kDefaultCpu100Ns;
        limits.ProcessMemoryLimit = kDefaultMemoryBytes;
        limits.JobMemoryLimit = kDefaultMemoryBytes;

        if (!SetInformationJobObject(
                job,
                JobObjectExtendedLimitInformation,
                &limits,
                sizeof(limits))) {
            CloseHandle(job);
            restoreAll(grants);
            FreeSid(appContainerSid);
            return false;
        }

        SIZE_T attributeBytes = 0;
        (void)InitializeProcThreadAttributeList(
            nullptr,
            1,
            0,
            &attributeBytes);
        if (attributeBytes == 0) {
            CloseHandle(job);
            restoreAll(grants);
            FreeSid(appContainerSid);
            return false;
        }

        std::vector<std::byte> attributeStorage(attributeBytes);
        auto* attributeList =
            reinterpret_cast<LPPROC_THREAD_ATTRIBUTE_LIST>(
                attributeStorage.data());

        if (!InitializeProcThreadAttributeList(
                attributeList,
                1,
                0,
                &attributeBytes)) {
            CloseHandle(job);
            restoreAll(grants);
            FreeSid(appContainerSid);
            return false;
        }

        SECURITY_CAPABILITIES securityCapabilities{};
        securityCapabilities.AppContainerSid = appContainerSid;

        if (!UpdateProcThreadAttribute(
                attributeList,
                0,
                PROC_THREAD_ATTRIBUTE_SECURITY_CAPABILITIES,
                &securityCapabilities,
                sizeof(securityCapabilities),
                nullptr,
                nullptr)) {
            DeleteProcThreadAttributeList(attributeList);
            CloseHandle(job);
            restoreAll(grants);
            FreeSid(appContainerSid);
            return false;
        }

        STARTUPINFOEXW startup{};
        startup.StartupInfo.cb = sizeof(startup);
        startup.lpAttributeList = attributeList;

        PROCESS_INFORMATION processInfo{};

        std::vector<wchar_t> environment;
        const auto appendEnvironment =
            [&environment](const std::wstring& entry) {
                environment.insert(
                    environment.end(),
                    entry.begin(),
                    entry.end());
                environment.push_back(L'\0');
            };

        appendEnvironment(L"PATH=C:\\Windows\\System32");
        appendEnvironment(L"SystemRoot=C:\\Windows");
        appendEnvironment(L"TEMP=" + root);
        appendEnvironment(L"TMP=" + root);
        appendEnvironment(L"LOCALAPPDATA=" + root);
        appendEnvironment(L"TRILLION_SANDBOX=1");
        appendEnvironment(L"TRILLION_SANDBOX_ROOT=" + root);
        environment.push_back(L'\0');

        const DWORD creationFlags =
            CREATE_SUSPENDED |
            CREATE_UNICODE_ENVIRONMENT |
            CREATE_NO_WINDOW |
            EXTENDED_STARTUPINFO_PRESENT;

        const BOOL created = CreateProcessW(
            executable.c_str(),
            nullptr,
            nullptr,
            nullptr,
            FALSE,
            creationFlags,
            environment.data(),
            root.c_str(),
            &startup.StartupInfo,
            &processInfo);

        DeleteProcThreadAttributeList(attributeList);
        FreeSid(appContainerSid);

        if (!created) {
            const DWORD errorCode = GetLastError();
            CloseHandle(job);
            restoreAll(grants);
            (void)DeleteAppContainerProfile(profileName.c_str());
            std::fprintf(
                stderr,
                "Trillion Windows sandbox CreateProcessW failed: %lu\n",
                static_cast<unsigned long>(errorCode));
            return false;
        }

        if (!AssignProcessToJobObject(job, processInfo.hProcess)) {
            (void)TerminateProcess(processInfo.hProcess, 1);
            CloseHandle(processInfo.hThread);
            CloseHandle(processInfo.hProcess);
            CloseHandle(job);
            restoreAll(grants);
            return false;
        }

        if (ResumeThread(processInfo.hThread) == static_cast<DWORD>(-1)) {
            (void)TerminateJobObject(job, 1);
            CloseHandle(processInfo.hThread);
            CloseHandle(processInfo.hProcess);
            CloseHandle(job);
            restoreAll(grants);
            return false;
        }

        CloseHandle(processInfo.hThread);

        {
            std::lock_guard<std::mutex> lock(mutex_);
            processes_.emplace(
                workload.workloadId,
                ProcessRecord{
                    processInfo.hProcess,
                    job,
                    profileName,
                    std::move(grants)
                });
        }

        return true;
    }

    void terminate(const std::string& workloadId) override {
        ProcessRecord record{};
        {
            std::lock_guard<std::mutex> lock(mutex_);
            const auto found = processes_.find(workloadId);
            if (found == processes_.end()) {
                return;
            }
            record = std::move(found->second);
            processes_.erase(found);
        }

        cleanupRecord(record);
    }

private:
    mutable std::mutex mutex_;
    std::unordered_map<std::string, ProcessRecord> processes_;
};

} // namespace

std::unique_ptr<SandboxBackend> createWindowsSandboxBackend() {
    return std::make_unique<WindowsSandboxBackend>();
}

} // namespace trillion::security

#else

namespace trillion::security {
std::unique_ptr<SandboxBackend> createWindowsSandboxBackend() {
    return {};
}
} // namespace trillion::security

#endif
