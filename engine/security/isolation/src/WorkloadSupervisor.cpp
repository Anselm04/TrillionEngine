#include "trillion/security/WorkloadSupervisor.hpp"

#include <utility>

namespace trillion::security {

WorkloadSupervisor::WorkloadSupervisor(SandboxBackend& backend)
    : backend_(backend) {}

LaunchResult WorkloadSupervisor::launch(
    const WorkloadSpec& workload,
    const IsolationRequirements& requirements) {
    if (workload.workloadId.empty() || workload.executable.empty()) {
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
