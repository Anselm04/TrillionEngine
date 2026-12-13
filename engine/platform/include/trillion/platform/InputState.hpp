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
    // Call once before polling events for each new frame.
    // Key hold state persists; press/release transitions are frame-local.
    void beginFrame() noexcept;
    void setKey(Key key, bool pressed) noexcept;
    [[nodiscard]] bool down(Key key) const noexcept;
    [[nodiscard]] bool pressed(Key key) const noexcept;
    [[nodiscard]] bool released(Key key) const noexcept;
    // Reset all input, including holds and frame transitions.
    void clear() noexcept;

private:
    static constexpr std::size_t kKeyCount = static_cast<std::size_t>(Key::Count);
    std::bitset<kKeyCount> keys_;
    std::bitset<kKeyCount> pressed_;
    std::bitset<kKeyCount> released_;
};

} // namespace trillion::platform
