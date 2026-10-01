#include "trillion/platform/InputState.hpp"

#include <cstddef>

namespace trillion::platform {
namespace {

[[nodiscard]] std::size_t indexOf(Key key) noexcept {
    return static_cast<std::size_t>(key);
}

} // namespace

void InputState::setKey(Key key, bool pressed) noexcept {
    const auto index = indexOf(key);
    if (index < kKeyCount) {
        keys_.set(index, pressed);
    }
}

bool InputState::down(Key key) const noexcept {
    const auto index = indexOf(key);
    return index < kKeyCount && keys_.test(index);
}

void InputState::clear() noexcept {
    keys_.reset();
}

} // namespace trillion::platform
