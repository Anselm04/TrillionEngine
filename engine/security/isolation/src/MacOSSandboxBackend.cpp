#include "trillion/security/NativeSandboxBackend.hpp"

#if defined(__APPLE__) && defined(__MACH__)

#include <sandbox.h>
#include <sys/resource.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

#include <cerrno>
#include <csignal>
#include <fcntl.h>
#include <cstdint>
#include <cstdlib>
#include <mutex>
#include <string>
#include <unordered_map>

namespace trillion::security {
namespace {

constexpr std::uint64_t kDefaultMemoryBytes = 256ULL * 1024ULL * 1024ULL;
constexpr rlim_t kDefaultCpuSeconds = 30;

bool setResourceLimits() {
    rlimit memoryLimit{};
    memoryLimit.rlim_cur = static_cast<rlim_t>(kDefaultMemoryBytes);
    memoryLimit.rlim_max = static_cast<rlim_t>(kDefaultMemoryBytes);
    if (setrlimit(RLIMIT_AS, &memoryLimit) != 0) {
        return false;
    }

    rlimit cpuLimit{};
    cpuLimit.rlim_cur = kDefaultCpuSeconds;
    cpuLimit.rlim_max = kDefaultCpuSeconds + 1;
    return setrlimit(RLIMIT_CPU, &cpuLimit) == 0;
}

bool enterNoNetworkSandbox() {
    char* error = nullptr;

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wdeprecated-declarations"
    const int result = sandbox_init(
        kSBXProfileNoNetwork,
        SANDBOX_NAMED,
        &error);
#pragma clang diagnostic pop

    if (error != nullptr) {
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wdeprecated-declarations"
        sandbox_free_error(error);
#pragma clang diagnostic pop
    }
    return result == 0;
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
            IsolationControl::NetworkDenyByDefault,
            IsolationControl::EnvironmentScrubbed,
            IsolationControl::SecretInheritanceBlocked,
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

            if (setpgid(0, 0) != 0 ||
                !setResourceLimits() ||
                !enterNoNetworkSandbox()) {
                (void)writeFailure(statusPipe[1], errno);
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
