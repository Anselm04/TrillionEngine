#pragma once

#include <compare>
#include <cstdint>
#include <functional>
#include <type_traits>

namespace trillion::core::foundation {

template <typename Tag, typename Rep = std::uint64_t>
class StrongId final {
    static_assert(std::is_integral_v<Rep>, "StrongId requires an integral representation.");

public:
    using representation_type = Rep;

    constexpr StrongId() noexcept = default;
    explicit constexpr StrongId(Rep value) noexcept : value_(value) {}

    [[nodiscard]] constexpr Rep value() const noexcept {
        return value_;
    }

    [[nodiscard]] constexpr bool valid() const noexcept {
        return value_ != Rep{};
    }

    constexpr auto operator<=>(const StrongId&) const noexcept = default;

private:
    Rep value_{};
};

template <typename Tag, typename Rep>
struct StrongIdHash final {
    [[nodiscard]] std::size_t operator()(StrongId<Tag, Rep> id) const noexcept {
        return std::hash<Rep>{}(id.value());
    }
};

} // namespace trillion::core::foundation
