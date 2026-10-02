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
                   path.access() != FilesystemAccess::Read;
        });

    if (workload.workloadId.empty() ||
        workload.executable.empty() ||
        !workload.sandboxRoot.valid() ||
        workload.sandboxRoot.access() != FilesystemAccess::Write ||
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
