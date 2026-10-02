#include "trillion/security/NativeSandboxBackend.hpp"

#if defined(__linux__) && !defined(__ANDROID__)

#include <linux/filter.h>
#include <linux/landlock.h>
#include <linux/seccomp.h>
#include <sys/prctl.h>
#include <sys/resource.h>
#include <sys/syscall.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

#include <cerrno>
#include <csignal>
#include <cstddef>
#include <cstdint>
#include <fcntl.h>
#include <filesystem>
#include <mutex>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace trillion::security {
namespace {

constexpr std::uint64_t kDefaultMemoryBytes = 256ULL * 1024ULL * 1024ULL;
constexpr rlim_t kDefaultCpuSeconds = 30;

#ifndef __NR_landlock_create_ruleset
constexpr bool kLandlockSyscallsAvailable = false;
#else
constexpr bool kLandlockSyscallsAvailable = true;
#endif

int landlockAbiVersion() {
#if defined(__NR_landlock_create_ruleset)
    const long result = syscall(
        __NR_landlock_create_ruleset,
        nullptr,
        0,
        LANDLOCK_CREATE_RULESET_VERSION);
    return result > 0 ? static_cast<int>(result) : 0;
#else
    return 0;
#endif
}

std::uint64_t handledFilesystemAccess(int abi) {
    std::uint64_t access =
        LANDLOCK_ACCESS_FS_EXECUTE |
        LANDLOCK_ACCESS_FS_WRITE_FILE |
        LANDLOCK_ACCESS_FS_READ_FILE |
        LANDLOCK_ACCESS_FS_READ_DIR |
        LANDLOCK_ACCESS_FS_REMOVE_DIR |
        LANDLOCK_ACCESS_FS_REMOVE_FILE |
        LANDLOCK_ACCESS_FS_MAKE_CHAR |
        LANDLOCK_ACCESS_FS_MAKE_DIR |
        LANDLOCK_ACCESS_FS_MAKE_REG |
        LANDLOCK_ACCESS_FS_MAKE_SOCK |
        LANDLOCK_ACCESS_FS_MAKE_FIFO |
        LANDLOCK_ACCESS_FS_MAKE_BLOCK |
        LANDLOCK_ACCESS_FS_MAKE_SYM;

#ifdef LANDLOCK_ACCESS_FS_REFER
    if (abi >= 2) {
        access |= LANDLOCK_ACCESS_FS_REFER;
    }
#endif
#ifdef LANDLOCK_ACCESS_FS_TRUNCATE
    if (abi >= 3) {
        access |= LANDLOCK_ACCESS_FS_TRUNCATE;
    }
#endif
    return access;
}

std::uint64_t readOnlyDirectoryAccess(int /*abi*/) {
    return LANDLOCK_ACCESS_FS_EXECUTE |
           LANDLOCK_ACCESS_FS_READ_FILE |
           LANDLOCK_ACCESS_FS_READ_DIR;
}

std::uint64_t readOnlyFileAccess() {
    return LANDLOCK_ACCESS_FS_EXECUTE |
           LANDLOCK_ACCESS_FS_READ_FILE;
}

bool addLandlockPathRule(
    int rulesetFd,
    const std::filesystem::path& path,
    std::uint64_t allowedAccess) {
#if defined(__NR_landlock_add_rule)
    const int pathFd = open(
        path.c_str(),
        O_PATH | O_CLOEXEC);
    if (pathFd < 0) {
        return false;
    }

    landlock_path_beneath_attr rule{};
    rule.allowed_access = allowedAccess;
    rule.parent_fd = pathFd;

    const long result = syscall(
        __NR_landlock_add_rule,
        rulesetFd,
        LANDLOCK_RULE_PATH_BENEATH,
        &rule,
        0);

    close(pathFd);
    return result == 0;
#else
    (void)rulesetFd;
    (void)path;
    (void)allowedAccess;
    return false;
#endif
}

bool installFilesystemDenyDefault(const WorkloadSpec& workload) {
#if defined(__NR_landlock_create_ruleset) &&     defined(__NR_landlock_add_rule) &&     defined(__NR_landlock_restrict_self)
    const int abi = landlockAbiVersion();
    if (abi <= 0 ||
        !workload.sandboxRoot.valid() ||
        workload.sandboxRoot.scope() != BrokeredPathScope::MutableRoot ||
        !workload.sandboxRoot.matchesCurrentObject()) {
        return false;
    }

    std::error_code error;
    const auto sandboxRoot =
        std::filesystem::weakly_canonical(
            workload.sandboxRoot.path(),
            error);
    if (error ||
        sandboxRoot != workload.sandboxRoot.path() ||
        !std::filesystem::is_directory(sandboxRoot, error) ||
        error) {
        return false;
    }

    const std::uint64_t handled = handledFilesystemAccess(abi);
    landlock_ruleset_attr ruleset{};
    ruleset.handled_access_fs = handled;

    const int rulesetFd = static_cast<int>(syscall(
        __NR_landlock_create_ruleset,
        &ruleset,
        sizeof(ruleset),
        0));
    if (rulesetFd < 0) {
        return false;
    }

    const std::uint64_t readOnlyDirectory = readOnlyDirectoryAccess(abi);
    const std::uint64_t readOnlyFile = readOnlyFileAccess();

    const std::vector<std::filesystem::path> runtimeDirectories{
        "/usr",
        "/lib",
        "/lib64"
    };
    for (const auto& path : runtimeDirectories) {
        if (std::filesystem::exists(path, error) &&
            !addLandlockPathRule(rulesetFd, path, readOnlyDirectory)) {
            close(rulesetFd);
            return false;
        }
        error.clear();
    }

    const std::vector<std::filesystem::path> runtimeFiles{
        "/etc/ld.so.cache",
        workload.executable
    };
    for (const auto& path : runtimeFiles) {
        if (std::filesystem::exists(path, error) &&
            !addLandlockPathRule(rulesetFd, path, readOnlyFile)) {
            close(rulesetFd);
            return false;
        }
        error.clear();
    }

    for (const auto& brokeredPath : workload.readOnlyPaths) {
        if (!brokeredPath.valid() ||
            brokeredPath.scope() != BrokeredPathScope::ReadOnly ||
            !brokeredPath.matchesCurrentObject()) {
            close(rulesetFd);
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
            close(rulesetFd);
            return false;
        }

        const auto access = std::filesystem::is_directory(path, error)
            ? readOnlyDirectory
            : readOnlyFile;
        if (error || !addLandlockPathRule(rulesetFd, path, access)) {
            close(rulesetFd);
            return false;
        }
        error.clear();
    }

    if (!addLandlockPathRule(rulesetFd, sandboxRoot, handled)) {
        close(rulesetFd);
        return false;
    }

    if (prctl(PR_SET_NO_NEW_PRIVS, 1, 0, 0, 0) != 0) {
        close(rulesetFd);
        return false;
    }

    const long restricted = syscall(
        __NR_landlock_restrict_self,
        rulesetFd,
        0);
    close(rulesetFd);

    if (restricted != 0) {
        return false;
    }

    return chdir(sandboxRoot.c_str()) == 0;
#else
    (void)workload;
    return false;
#endif
}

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

bool installNoChildProcessFilter() {
    if (prctl(PR_SET_NO_NEW_PRIVS, 1, 0, 0, 0) != 0) {
        return false;
    }

    sock_filter filter[] = {
        BPF_STMT(BPF_LD | BPF_W | BPF_ABS,
                 static_cast<std::uint32_t>(offsetof(seccomp_data, nr))),
#ifdef __NR_clone
        BPF_JUMP(BPF_JMP | BPF_JEQ | BPF_K, __NR_clone, 0, 1),
        BPF_STMT(BPF_RET | BPF_K, SECCOMP_RET_ERRNO | (EPERM & SECCOMP_RET_DATA)),
#endif
#ifdef __NR_clone3
        BPF_JUMP(BPF_JMP | BPF_JEQ | BPF_K, __NR_clone3, 0, 1),
        BPF_STMT(BPF_RET | BPF_K, SECCOMP_RET_ERRNO | (EPERM & SECCOMP_RET_DATA)),
#endif
#ifdef __NR_fork
        BPF_JUMP(BPF_JMP | BPF_JEQ | BPF_K, __NR_fork, 0, 1),
        BPF_STMT(BPF_RET | BPF_K, SECCOMP_RET_ERRNO | (EPERM & SECCOMP_RET_DATA)),
#endif
#ifdef __NR_vfork
        BPF_JUMP(BPF_JMP | BPF_JEQ | BPF_K, __NR_vfork, 0, 1),
        BPF_STMT(BPF_RET | BPF_K, SECCOMP_RET_ERRNO | (EPERM & SECCOMP_RET_DATA)),
#endif
#ifdef __NR_ptrace
        BPF_JUMP(BPF_JMP | BPF_JEQ | BPF_K, __NR_ptrace, 0, 1),
        BPF_STMT(BPF_RET | BPF_K, SECCOMP_RET_ERRNO | (EPERM & SECCOMP_RET_DATA)),
#endif
        BPF_STMT(BPF_RET | BPF_K, SECCOMP_RET_ALLOW),
    };

    sock_fprog program{};
    program.len = static_cast<unsigned short>(
        sizeof(filter) / sizeof(filter[0]));
    program.filter = filter;

    return prctl(PR_SET_SECCOMP, SECCOMP_MODE_FILTER, &program) == 0;
}

bool writeFailure(int fd, int errorCode) {
    const int value = errorCode == 0 ? EINVAL : errorCode;
    const auto written = write(fd, &value, sizeof(value));
    return written == static_cast<ssize_t>(sizeof(value));
}

class LinuxSandboxBackend final : public SandboxBackend {
public:
    ~LinuxSandboxBackend() override {
        std::lock_guard<std::mutex> lock(mutex_);
        for (const auto& [id, pid] : processes_) {
            (void)id;
            kill(pid, SIGKILL);
            (void)waitpid(pid, nullptr, 0);
        }
    }

    [[nodiscard]] std::string name() const override {
        return "trillion-linux-native";
    }

    [[nodiscard]] IsolationCapabilities capabilities() const override {
        std::vector<IsolationControl> controls{
            IsolationControl::ProcessBoundary,
            IsolationControl::MemoryIsolation,
            IsolationControl::EnvironmentScrubbed,
            IsolationControl::SecretInheritanceBlocked,
            IsolationControl::ChildProcessRestricted,
            IsolationControl::CpuQuota,
            IsolationControl::MemoryQuota,
            IsolationControl::CrashContainment,
            IsolationControl::RestartableWorkload
        };
        if (kLandlockSyscallsAvailable && landlockAbiVersion() > 0) {
            controls.push_back(IsolationControl::FilesystemDenyByDefault);
        }
        return IsolationCapabilities{std::move(controls)};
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

            if (setpgid(0, 0) != 0 ||
                prctl(PR_SET_DUMPABLE, 0, 0, 0, 0) != 0 ||
                !setResourceLimits() ||
                !installFilesystemDenyDefault(workload) ||
                !installNoChildProcessFilter()) {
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

std::unique_ptr<SandboxBackend> createLinuxSandboxBackend() {
    return std::make_unique<LinuxSandboxBackend>();
}

} // namespace trillion::security

#else

namespace trillion::security {
std::unique_ptr<SandboxBackend> createLinuxSandboxBackend() {
    return {};
}
} // namespace trillion::security

#endif
