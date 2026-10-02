#include "trillion/security/Isolation.hpp"

#include <algorithm>

namespace trillion::security {

IsolationRequirements IsolationPolicy::pitBullDefault() {
    return IsolationRequirements{{
        IsolationControl::ProcessBoundary,
        IsolationControl::MemoryIsolation,
        IsolationControl::FilesystemDenyByDefault,
        IsolationControl::NetworkDenyByDefault,
        IsolationControl::EnvironmentScrubbed,
        IsolationControl::SecretInheritanceBlocked,
        IsolationControl::ChildProcessRestricted,
        IsolationControl::CpuQuota,
        IsolationControl::MemoryQuota,
        IsolationControl::ExecutionTimeout,
        IsolationControl::IpcMessageValidation,
        IsolationControl::IpcSizeLimit,
        IsolationControl::IpcRateLimit,
        IsolationControl::CrashContainment,
        IsolationControl::RestartableWorkload,
        IsolationControl::AuditTrail
    }};
}

IsolationAssessment IsolationPolicy::assess(
    const IsolationRequirements& requirements,
    const IsolationCapabilities& capabilities) {
    IsolationAssessment result;

    for (const auto required : requirements.required) {
        const bool present = std::find(
            capabilities.enforced.begin(),
            capabilities.enforced.end(),
            required) != capabilities.enforced.end();

        if (!present) {
            result.missing.push_back(required);
        }
    }

    result.allowed = result.missing.empty();
    return result;
}

} // namespace trillion::security
