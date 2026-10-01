#include "trillion/platform/Clock.hpp"
#include "trillion/platform/HeadlessWindow.hpp"
#include "trillion/platform/InputState.hpp"

#include <cassert>
#include <stdexcept>

int main() {
    using namespace trillion::platform;

    Clock clock;
    assert(clock.elapsedSeconds() >= 0.0);
    assert(clock.tickSeconds() >= 0.0);

    InputState input;
    assert(!input.down(Key::W));
    input.setKey(Key::W, true);
    assert(input.down(Key::W));
    input.clear();
    assert(!input.down(Key::W));

    HeadlessWindow window{{.title = "Test", .width = 1920, .height = 1080, .mode = WindowMode::Windowed}};
    assert(!window.isOpen());
    assert(window.width() == 1920);
    assert(window.height() == 1080);
    window.open();
    assert(window.isOpen());
    window.pollEvents();
    window.close();
    assert(!window.isOpen());

    bool rejectedInvalidWindow = false;
    try {
        HeadlessWindow invalid{{.title = "Invalid", .width = 0, .height = 720, .mode = WindowMode::Headless}};
    } catch (const std::invalid_argument&) {
        rejectedInvalidWindow = true;
    }
    assert(rejectedInvalidWindow);

    return 0;
}
