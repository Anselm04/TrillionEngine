#include "trillion/core/foundation/RuntimeProfile.hpp"

namespace trillion::core::foundation {

Result<void> RuntimeLimits::validate() const {
    if (logicalProcessorCount.has_value() && *logicalProcessorCount == 0U) {
        return Result<void>::failure(Error::make(
            ErrorCode::InvalidArgument,
            "logicalProcessorCount must be greater than zero when specified."));
    }

    if (preferredWorkerCount.has_value() && *preferredWorkerCount == 0U) {
        return Result<void>::failure(Error::make(
            ErrorCode::InvalidArgument,
            "preferredWorkerCount must be greater than zero when specified."));
    }

    if (physicalMemoryBytes.has_value() &&
        memoryBudgetBytes.has_value() &&
        *memoryBudgetBytes > *physicalMemoryBytes) {
        return Result<void>::failure(Error::make(
            ErrorCode::InvalidArgument,
            "memoryBudgetBytes cannot exceed known physicalMemoryBytes."));
    }

    return Result<void>::success();
}

Result<void> RuntimeProfile::validate() const {
    const auto targetResult = target.validate();
    if (!targetResult) {
        return Result<void>::failure(*targetResult.error());
    }

    const auto limitsResult = limits.validate();
    if (!limitsResult) {
        return Result<void>::failure(*limitsResult.error());
    }

    if (target.environment == ExecutionEnvironment::Browser) {
        if (traits.supportsChildProcesses) {
            return Result<void>::failure(Error::make(
                ErrorCode::InvalidArgument,
                "Browser runtime profiles must not claim child-process support."));
        }

        if (traits.supportsDynamicLibraries) {
            return Result<void>::failure(Error::make(
                ErrorCode::InvalidArgument,
                "Browser runtime profiles must not claim native dynamic-library support."));
        }
    }

    if (target.environment == ExecutionEnvironment::Headless &&
        target.deviceClass == DeviceClass::Phone) {
        return Result<void>::failure(Error::make(
            ErrorCode::InvalidArgument,
            "A phone target cannot be classified as a headless runtime."));
    }

    return Result<void>::success();
}

} // namespace trillion::core::foundation
