#pragma once

#include <compare>
#include <cstdint>
#include <string>

namespace trillion::core::foundation {

struct ApiVersion final {
    std::uint32_t major{0};
    std::uint32_t minor{0};
    std::uint32_t patch{0};

    constexpr auto operator<=>(const ApiVersion&) const noexcept = default;

    [[nodiscard]] std::string toString() const;

    [[nodiscard]] constexpr bool supports(ApiVersion required) const noexcept {
        return major == required.major && *this >= required;
    }
};

} // namespace trillion::core::foundation
