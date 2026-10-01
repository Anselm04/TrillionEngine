#pragma once

#include <bitset>
#include <cstddef>
#include <cstdint>

namespace trillion::platform {

enum class Key : std::uint16_t {
    Unknown = 0,
    Escape,
    Space,
    Up,
    Down,
    Left,
    Right,
    W,
    A,
    S,
    D,
    Q,
    E,
    Count
};

class InputState final {
public:
    void setKey(Key key, bool pressed) noexcept;
    [[nodiscard]] bool down(Key key) const noexcept;
    void clear() noexcept;

private:
    static constexpr std::size_t kKeyCount = static_cast<std::size_t>(Key::Count);
    std::bitset<kKeyCount> keys_;
};

} // namespace trillion::platform
