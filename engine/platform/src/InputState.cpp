#include "trillion/platform/InputState.hpp"

#include <cstddef>

namespace trillion::platform {
namespace {

[[nodiscard]] std::size_t indexOf(Key key) noexcept {
    return static_cast<std::size_t>(key);
}

} // namespace

void InputState::beginFrame() noexcept {
    pressed_.reset();
    released_.reset();
}

void InputState::setKey(Key key, bool isPressed) noexcept {
    const auto index = indexOf(key);
    if (index == 0 || index >= kKeyCount) {
        return;
    }
    const bool wasPressed = keys_.test(index);
    if (isPressed && !wasPressed) {
        pressed_.set(index);
    } else if (!isPressed && wasPressed) {
        released_.set(index);
    }
    keys_.set(index, isPressed);
}

bool InputState::down(Key key) const noexcept {
    const auto index = indexOf(key);
    return index > 0 && index < kKeyCount && keys_.test(index);
}

bool InputState::pressed(Key key) const noexcept {
    const auto index = indexOf(key);
    return index > 0 && index < kKeyCount && pressed_.test(index);
}

bool InputState::released(Key key) const noexcept {
    const auto index = indexOf(key);
    return index > 0 && index < kKeyCount && released_.test(index);
}

void InputState::clear() noexcept {
    keys_.reset();
    pressed_.reset();
    released_.reset();
}

} // namespace trillion::platform
