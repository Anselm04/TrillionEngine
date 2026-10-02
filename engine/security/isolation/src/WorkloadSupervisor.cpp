#include "trillion/security/WorkloadSupervisor.hpp"

#include <algorithm>
#include <utility>

namespace trillion::security {

WorkloadSupervisor::WorkloadSupervisor(SandboxBackend& backend)
    : backend_(backend) {}

LaunchResult WorkloadSupervisor::launch(
    const WorkloadSpec& workload,
    const IsolationRequirements& requirements) {
    const bool invalidReadOnlyPath = std::any_of(
        workload.readOnlyPaths.begin(),
        workload.readOnlyPaths.end(),
        [](const BrokeredFilesystemPath& path) {
            return !path.valid() ||
                   path.scope() != BrokeredPathScope::ReadOnly ||
                   !path.allows(FilesystemAccess::Read) ||
                   !path.matchesCurrentObject();
        });

    if (workload.workloadId.empty() ||
        workload.executable.empty() ||
        !workload.sandboxRoot.valid() ||
        workload.sandboxRoot.scope() != BrokeredPathScope::MutableRoot ||
        !workload.sandboxRoot.matchesCurrentObject() ||
        !workload.sandboxRoot.allows(FilesystemAccess::Read) ||
        !workload.sandboxRoot.allows(FilesystemAccess::Write) ||
        !workload.sandboxRoot.allows(FilesystemAccess::Create) ||
        !workload.sandboxRoot.allows(FilesystemAccess::Remove) ||
        invalidReadOnlyPath) {
        return LaunchResult{LaunchStatus::RejectedInvalidWorkload, {}};
    }

    auto assessment = IsolationPolicy::assess(
        requirements,
        backend_.capabilities());

    if (!assessment.allowed) {
        return LaunchResult{
            LaunchStatus::RejectedInsufficientIsolation,
            std::move(assessment)
        };
    }

    if (!backend_.launch(workload)) {
        return LaunchResult{
            LaunchStatus::BackendLaunchFailed,
            std::move(assessment)
        };
    }

    return LaunchResult{
        LaunchStatus::Launched,
        std::move(assessment)
    };
}

} // namespace trillion::security
