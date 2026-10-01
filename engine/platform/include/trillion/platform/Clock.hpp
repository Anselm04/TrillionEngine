#pragma once

#include <chrono>

namespace trillion::platform {

class Clock final {
public:
    Clock() noexcept;

    void reset() noexcept;
    [[nodiscard]] double tickSeconds() noexcept;
    [[nodiscard]] double elapsedSeconds() const noexcept;

private:
    using NativeClock = std::chrono::steady_clock;
    NativeClock::time_point start_;
    NativeClock::time_point last_;
};

} // namespace trillion::platform
