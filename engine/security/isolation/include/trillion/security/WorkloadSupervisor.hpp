#pragma once

#include "trillion/security/SandboxBackend.hpp"

namespace trillion::security {

enum class LaunchStatus {
    Launched,
    RejectedInvalidWorkload,
    RejectedInsufficientIsolation,
    BackendLaunchFailed
};

struct LaunchResult {
    LaunchStatus status{LaunchStatus::RejectedInvalidWorkload};
    IsolationAssessment assessment{};
};

class WorkloadSupervisor final {
public:
    explicit WorkloadSupervisor(SandboxBackend& backend);

    [[nodiscard]] LaunchResult launch(
        const WorkloadSpec& workload,
        const IsolationRequirements& requirements);

private:
    SandboxBackend& backend_;
};

} // namespace trillion::security
