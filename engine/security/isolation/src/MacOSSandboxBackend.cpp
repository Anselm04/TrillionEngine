#include "trillion/security/NativeSandboxBackend.hpp"

#if defined(__APPLE__)
#include <TargetConditionals.h>
#endif

#if defined(__APPLE__) && defined(__MACH__) && defined(TARGET_OS_OSX) && TARGET_OS_OSX

#include <sandbox.h>
#include <sys/resource.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

#include <cerrno>
#include <csignal>
#include <cstdint>
#include <cstdio>
#include <filesystem>
#include <fcntl.h>
#include <mutex>
#include <sstream>
#include <string>
#include <unordered_map>

namespace trillion::security {
namespace {

constexpr rlim_t kDefaultCpuSeconds = 30;

bool setResourceLimits() {
    rlimit cpuLimit{};
    cpuLimit.rlim_cur = kDefaultCpuSeconds;
    cpuLimit.rlim_max = kDefaultCpuSeconds + 1;
    return setrlimit(RLIMIT_CPU, &cpuLimit) == 0;
}

std::string escapeProfileString(const std::string& value) {
    std::string escaped;
    escaped.reserve(value.size());
    for (const char ch : value) {
        if (ch == '\\' || ch == '"') {
            escaped.push_back('\\');
        }
        escaped.push_back(ch);
    }
    return escaped;
}

bool enterFilesystemAndNetworkSandbox(const WorkloadSpec& workload) {
    if (!workload.sandboxRoot.valid() ||
        workload.sandboxRoot.scope() != BrokeredPathScope::MutableRoot ||
        !workload.sandboxRoot.matchesCurrentObject()) {
        return false;
    }

    std::error_code error;
    const auto root =
        std::filesystem::weakly_canonical(
            workload.sandboxRoot.path(),
            error);
    if (error ||
        root != workload.sandboxRoot.path() ||
        !std::filesystem::is_directory(root, error) ||
        error) {
        return false;
    }

    std::ostringstream profile;
    profile
        << "(version 1)"
        << "(deny default)"
        << "(allow process-exec)"
        << "(allow process-fork)"
        << "(allow signal (target same-sandbox))"
        << "(allow sysctl-read)"
        << "(allow mach-lookup)"
        << "(allow file-read* (literal \"/\"))"
        << "(allow file-read* (subpath \"/System\"))"
        << "(allow file-read* (subpath \"/usr\"))"
        << "(allow file-read* (subpath \"/Library\"))"
        << "(allow file-read* (subpath \"/private/var/db/dyld\"))"
        << "(allow file-read* (literal \"/dev/null\"))"
        << "(allow file-read* (literal \"/dev/urandom\"))"
        << "(allow file-read* (literal \"/dev/random\"))";

    const auto executablePath =
        std::filesystem::absolute(workload.executable, error)
            .lexically_normal();
    if (error) {
        return false;
    }

    profile
        << "(allow file-read* (subpath \""
        << escapeProfileString(executablePath.parent_path().string())
        << "\"))"
        << "(allow file-read* (literal \""
        << escapeProfileString(executablePath.string())
        << "\"))"
        << "(allow file-read* file-write* (subpath \""
        << escapeProfileString(root.string())
        << "\"))";

    for (const auto& brokeredPath : workload.readOnlyPaths) {
        if (!brokeredPath.valid() ||
            brokeredPath.scope() != BrokeredPathScope::ReadOnly ||
            !brokeredPath.matchesCurrentObject()) {
            return false;
        }

        const auto path =
            std::filesystem::weakly_canonical(
                brokeredPath.path(),
                error);
        if (error ||
            path != brokeredPath.path() ||
            !std::filesystem::exists(path, error) ||
            error) {
            return false;
        }

        profile
            << "(allow file-read* (subpath \""
            << escapeProfileString(path.string())
            << "\"))";
    }

    char* sandboxError = nullptr;
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wdeprecated-declarations"
    const int result = sandbox_init(
        profile.str().c_str(),
        0,
        &sandboxError);
#pragma clang diagnostic pop

    if (result != 0 && sandboxError != nullptr) {
        std::fprintf(
            stderr,
            "Trillion macOS sandbox_init failed: %s\n",
            sandboxError);
    }

    if (sandboxError != nullptr) {
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wdeprecated-declarations"
        sandbox_free_error(sandboxError);
#pragma clang diagnostic pop
    }

    if (result != 0) {
        return false;
    }

    return chdir(root.c_str()) == 0;
}

bool writeFailure(int fd, int errorCode) {
    const int value = errorCode == 0 ? EINVAL : errorCode;
    const auto written = write(fd, &value, sizeof(value));
    return written == static_cast<ssize_t>(sizeof(value));
}

class MacOSSandboxBackend final : public SandboxBackend {
public:
    ~MacOSSandboxBackend() override {
        std::lock_guard<std::mutex> lock(mutex_);
        for (const auto& [id, pid] : processes_) {
            (void)id;
            kill(pid, SIGKILL);
            (void)waitpid(pid, nullptr, 0);
        }
    }

    [[nodiscard]] std::string name() const override {
        return "trillion-macos-native";
    }

    [[nodiscard]] IsolationCapabilities capabilities() const override {
        return IsolationCapabilities{{
            IsolationControl::ProcessBoundary,
            IsolationControl::MemoryIsolation,
            IsolationControl::FilesystemDenyByDefault,
            IsolationControl::NetworkDenyByDefault,
            IsolationControl::EnvironmentScrubbed,
            IsolationControl::SecretInheritanceBlocked,
            IsolationControl::CpuQuota,
            IsolationControl::CrashContainment,
            IsolationControl::RestartableWorkload
        }};
    }

    [[nodiscard]] bool launch(const WorkloadSpec& workload) override {
        if (workload.workloadId.empty() ||
            workload.executable.empty() ||
            !workload.sandboxRoot.valid() ||
            workload.sandboxRoot.scope() != BrokeredPathScope::MutableRoot) {
            return false;
        }

        {
            std::lock_guard<std::mutex> lock(mutex_);
            if (processes_.contains(workload.workloadId)) {
                return false;
            }
        }

        int statusPipe[2]{};
        if (pipe(statusPipe) != 0) {
            return false;
        }

        const int flags = fcntl(statusPipe[1], F_GETFD);
        if (flags < 0 ||
            fcntl(statusPipe[1], F_SETFD, flags | FD_CLOEXEC) != 0) {
            close(statusPipe[0]);
            close(statusPipe[1]);
            return false;
        }

        const pid_t pid = fork();
        if (pid < 0) {
            close(statusPipe[0]);
            close(statusPipe[1]);
            return false;
        }

        if (pid == 0) {
            close(statusPipe[0]);

            if (setpgid(0, 0) != 0) {
                (void)writeFailure(statusPipe[1], 1000 + (errno == 0 ? 1 : errno));
                _exit(126);
            }
            if (!setResourceLimits()) {
                (void)writeFailure(statusPipe[1], 2000 + (errno == 0 ? 1 : errno));
                _exit(126);
            }
            if (!enterFilesystemAndNetworkSandbox(workload)) {
                (void)writeFailure(statusPipe[1], 3000 + (errno == 0 ? 1 : errno));
                _exit(126);
            }

            char* const argv[] = {
                const_cast<char*>(workload.executable.c_str()),
                nullptr
            };
            char pathEnvironment[] = "PATH=/usr/bin:/bin";
            char sandboxEnvironment[] = "TRILLION_SANDBOX=1";
            char* const envp[] = {
                pathEnvironment,
                sandboxEnvironment,
                nullptr
            };

            execve(workload.executable.c_str(), argv, envp);
            (void)writeFailure(statusPipe[1], errno);
            _exit(127);
        }

        close(statusPipe[1]);
        int childError = 0;
        const ssize_t bytes = read(statusPipe[0], &childError, sizeof(childError));
        close(statusPipe[0]);

        if (bytes > 0) {
            std::fprintf(
                stderr,
                "Trillion macOS sandbox child setup/exec failed: %d\n",
                childError);
            (void)waitpid(pid, nullptr, 0);
            return false;
        }

        {
            std::lock_guard<std::mutex> lock(mutex_);
            processes_.emplace(workload.workloadId, pid);
        }
        return true;
    }

    void terminate(const std::string& workloadId) override {
        pid_t pid = -1;
        {
            std::lock_guard<std::mutex> lock(mutex_);
            const auto found = processes_.find(workloadId);
            if (found == processes_.end()) {
                return;
            }
            pid = found->second;
            processes_.erase(found);
        }

        kill(-pid, SIGKILL);
        kill(pid, SIGKILL);
        (void)waitpid(pid, nullptr, 0);
    }

private:
    mutable std::mutex mutex_;
    std::unordered_map<std::string, pid_t> processes_;
};

} // namespace

std::unique_ptr<SandboxBackend> createMacOSSandboxBackend() {
    return std::make_unique<MacOSSandboxBackend>();
}

} // namespace trillion::security

#else

namespace trillion::security {
std::unique_ptr<SandboxBackend> createMacOSSandboxBackend() {
    return {};
}
} // namespace trillion::security

#endif
