#include "trillion/security/NativeSandboxBackend.hpp"

#if defined(_WIN32)

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

#include <cstdint>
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
        CP_UTF8, MB_ERR_INVALID_CHARS, text.data(),
        static_cast<int>(text.size()), nullptr, 0);

    if (size <= 0) {
        return {};
    }

    std::wstring result(static_cast<std::size_t>(size), L'\0');
    if (MultiByteToWideChar(
            CP_UTF8, MB_ERR_INVALID_CHARS, text.data(),
            static_cast<int>(text.size()), result.data(), size) != size) {
        return {};
    }
    return result;
}

struct ProcessRecord {
    HANDLE process{nullptr};
    HANDLE job{nullptr};
};

class WindowsSandboxBackend final : public SandboxBackend {
public:
    ~WindowsSandboxBackend() override {
        std::lock_guard<std::mutex> lock(mutex_);
        for (auto& [id, record] : processes_) {
            (void)id;
            if (record.job != nullptr) {
                TerminateJobObject(record.job, 1);
            }
            if (record.process != nullptr) {
                CloseHandle(record.process);
            }
            if (record.job != nullptr) {
                CloseHandle(record.job);
            }
        }
    }

    [[nodiscard]] std::string name() const override {
        return "trillion-windows-native";
    }

    [[nodiscard]] IsolationCapabilities capabilities() const override {
        return IsolationCapabilities{{
            IsolationControl::ProcessBoundary,
            IsolationControl::MemoryIsolation,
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
        if (workload.workloadId.empty() || workload.executable.empty()) {
            return false;
        }

        {
            std::lock_guard<std::mutex> lock(mutex_);
            if (processes_.contains(workload.workloadId)) {
                return false;
            }
        }

        const std::wstring executable = widen(workload.executable);
        if (executable.empty()) {
            return false;
        }

        HANDLE job = CreateJobObjectW(nullptr, nullptr);
        if (job == nullptr) {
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
            return false;
        }

        STARTUPINFOW startup{};
        startup.cb = sizeof(startup);
        PROCESS_INFORMATION processInfo{};

        std::vector<wchar_t> environment{
            L'P', L'A', L'T', L'H', L'=',
            L'C', L':', L'\\', L'W', L'i', L'n', L'd', L'o', L'w', L's',
            L'\\', L'S', L'y', L's', L't', L'e', L'm', L'3', L'2', L'\0',
            L'T', L'R', L'I', L'L', L'L', L'I', L'O', L'N', L'_',
            L'S', L'A', L'N', L'D', L'B', L'O', L'X', L'=', L'1', L'\0',
            L'\0'
        };

        const DWORD creationFlags =
            CREATE_SUSPENDED |
            CREATE_UNICODE_ENVIRONMENT |
            CREATE_NO_WINDOW;

        if (!CreateProcessW(
                executable.c_str(),
                nullptr,
                nullptr,
                nullptr,
                FALSE,
                creationFlags,
                environment.data(),
                nullptr,
                &startup,
                &processInfo)) {
            CloseHandle(job);
            return false;
        }

        if (!AssignProcessToJobObject(job, processInfo.hProcess)) {
            TerminateProcess(processInfo.hProcess, 1);
            CloseHandle(processInfo.hThread);
            CloseHandle(processInfo.hProcess);
            CloseHandle(job);
            return false;
        }

        if (ResumeThread(processInfo.hThread) == static_cast<DWORD>(-1)) {
            TerminateJobObject(job, 1);
            CloseHandle(processInfo.hThread);
            CloseHandle(processInfo.hProcess);
            CloseHandle(job);
            return false;
        }

        CloseHandle(processInfo.hThread);

        {
            std::lock_guard<std::mutex> lock(mutex_);
            processes_.emplace(
                workload.workloadId,
                ProcessRecord{processInfo.hProcess, job});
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
            record = found->second;
            processes_.erase(found);
        }

        if (record.job != nullptr) {
            TerminateJobObject(record.job, 1);
        }
        if (record.process != nullptr) {
            WaitForSingleObject(record.process, 5000);
            CloseHandle(record.process);
        }
        if (record.job != nullptr) {
            CloseHandle(record.job);
        }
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
