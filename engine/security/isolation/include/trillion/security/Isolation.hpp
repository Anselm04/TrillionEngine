#pragma once

#include <cstdint>
#include <string>
#include <vector>

namespace trillion::security {

enum class IsolationControl : std::uint32_t {
    ProcessBoundary,
    MemoryIsolation,
    FilesystemDenyByDefault,
    NetworkDenyByDefault,
    EnvironmentScrubbed,
    SecretInheritanceBlocked,
    ChildProcessRestricted,
    CpuQuota,
    MemoryQuota,
    ExecutionTimeout,
    IpcMessageValidation,
    IpcSizeLimit,
    IpcRateLimit,
    CrashContainment,
    RestartableWorkload,
    AuditTrail
};

struct IsolationRequirements {
    std::vector<IsolationControl> required;
};

struct IsolationCapabilities {
    std::vector<IsolationControl> enforced;
};

struct IsolationAssessment {
    bool allowed{false};
    std::vector<IsolationControl> missing;
};

class IsolationPolicy final {
public:
    [[nodiscard]] static IsolationRequirements pitBullDefault();
    [[nodiscard]] static IsolationAssessment assess(
        const IsolationRequirements& requirements,
        const IsolationCapabilities& capabilities);
};

} // namespace trillion::security
