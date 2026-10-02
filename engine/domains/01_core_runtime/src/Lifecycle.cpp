#include "trillion/core/foundation/Lifecycle.hpp"

#include <string>

namespace trillion::core::foundation {

std::string_view toString(
    const LifecycleState state) noexcept {
    switch (state) {
    case LifecycleState::Constructed: return "constructed";
    case LifecycleState::Configured: return "configured";
    case LifecycleState::Starting: return "starting";
    case LifecycleState::Running: return "running";
    case LifecycleState::Stopping: return "stopping";
    case LifecycleState::Stopped: return "stopped";
    case LifecycleState::Failed: return "failed";
    }

    return "unknown";
}

bool canTransition(
    const LifecycleState from,
    const LifecycleState to) noexcept {
    switch (from) {
    case LifecycleState::Constructed:
        return to == LifecycleState::Configured ||
               to == LifecycleState::Failed;
    case LifecycleState::Configured:
        return to == LifecycleState::Starting ||
               to == LifecycleState::Failed;
    case LifecycleState::Starting:
        return to == LifecycleState::Running ||
               to == LifecycleState::Stopping ||
               to == LifecycleState::Failed;
    case LifecycleState::Running:
        return to == LifecycleState::Stopping ||
               to == LifecycleState::Failed;
    case LifecycleState::Stopping:
        return to == LifecycleState::Stopped ||
               to == LifecycleState::Failed;
    case LifecycleState::Stopped:
        return to == LifecycleState::Configured ||
               to == LifecycleState::Starting ||
               to == LifecycleState::Failed;
    case LifecycleState::Failed:
        return to == LifecycleState::Stopping ||
               to == LifecycleState::Stopped ||
               to == LifecycleState::Configured;
    }

    return false;
}

Result<void> validateTransition(
    const LifecycleState from,
    const LifecycleState to) {
    if (canTransition(from, to)) {
        return Result<void>::success();
    }

    return Result<void>::failure(Error::make(
        ErrorCode::InvalidState,
        "Invalid core lifecycle transition from " +
            std::string(toString(from)) + " to " +
            std::string(toString(to))));
}

} // namespace trillion::core::foundation
