#pragma once

#include "Result.hpp"

#include <cstdint>
#include <string_view>

namespace trillion::core::foundation {

enum class LifecycleState : std::uint8_t {
    Constructed,
    Configured,
    Starting,
    Running,
    Stopping,
    Stopped,
    Failed
};

[[nodiscard]] std::string_view toString(
    LifecycleState state) noexcept;

[[nodiscard]] bool canTransition(
    LifecycleState from,
    LifecycleState to) noexcept;

// This function can allocate while constructing diagnostic text and therefore
// intentionally is not noexcept. Callers receive a normal Result failure for
// invalid transitions; allocation failures are not disguised as termination.
[[nodiscard]] Result<void> validateTransition(
    LifecycleState from,
    LifecycleState to);

} // namespace trillion::core::foundation
