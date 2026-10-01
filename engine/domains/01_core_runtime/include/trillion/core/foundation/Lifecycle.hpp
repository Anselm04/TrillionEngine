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

[[nodiscard]] std::string_view toString(LifecycleState state) noexcept;
[[nodiscard]] bool canTransition(LifecycleState from, LifecycleState to) noexcept;
[[nodiscard]] Result<void> validateTransition(
    LifecycleState from,
    LifecycleState to) noexcept;

} // namespace trillion::core::foundation
