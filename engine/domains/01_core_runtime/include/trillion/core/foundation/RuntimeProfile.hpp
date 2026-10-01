#pragma once

#include "CapabilitySet.hpp"
#include "PlatformTarget.hpp"
#include "Result.hpp"

#include <cstdint>
#include <optional>

namespace trillion::core::foundation {

struct RuntimeLimits final {
    std::optional<std::uint32_t> logicalProcessorCount{};
    std::optional<std::uint64_t> physicalMemoryBytes{};
    std::optional<std::uint64_t> memoryBudgetBytes{};
    std::optional<std::uint64_t> storageBudgetBytes{};
    std::optional<std::uint32_t> preferredWorkerCount{};

    [[nodiscard]] Result<void> validate() const;
};

struct RuntimeTraits final {
    bool supportsThreads{true};
    bool supportsDynamicLibraries{true};
    bool supportsChildProcesses{true};
    bool supportsPersistentFilesystem{true};
    bool supportsNetworking{true};
    bool supportsBackgroundExecution{true};
    bool supportsSuspendResume{true};
    bool batteryPowered{false};
    bool thermallyConstrained{false};
    bool memoryConstrained{false};
};

struct RuntimeProfile final {
    PlatformTarget target{};
    RuntimeLimits limits{};
    RuntimeTraits traits{};
    CapabilitySet capabilities{};

    [[nodiscard]] Result<void> validate() const;
};

} // namespace trillion::core::foundation
