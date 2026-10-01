#include "trillion/platform/Clock.hpp"

#include <chrono>

namespace trillion::platform {

Clock::Clock() noexcept {
    reset();
}

void Clock::reset() noexcept {
    start_ = NativeClock::now();
    last_ = start_;
}

double Clock::tickSeconds() noexcept {
    const auto now = NativeClock::now();
    const std::chrono::duration<double> delta = now - last_;
    last_ = now;
    return delta.count();
}

double Clock::elapsedSeconds() const noexcept {
    const std::chrono::duration<double> elapsed = NativeClock::now() - start_;
    return elapsed.count();
}

} // namespace trillion::platform
