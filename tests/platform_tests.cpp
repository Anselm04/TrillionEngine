#include "trillion/platform/Clock.hpp"
#include "TestSupport.hpp"
#include "trillion/platform/HeadlessWindow.hpp"
#include "trillion/platform/InputState.hpp"

#include <stdexcept>

int main() {
    using namespace trillion::platform;

    Clock clock;
    TRILLION_TEST_CHECK(clock.elapsedSeconds() >= 0.0);
    TRILLION_TEST_CHECK(clock.tickSeconds() >= 0.0);

    InputState input;
    TRILLION_TEST_CHECK(!input.down(Key::W));
    input.setKey(Key::W, true);
    TRILLION_TEST_CHECK(input.down(Key::W));
    input.clear();
    TRILLION_TEST_CHECK(!input.down(Key::W));

    HeadlessWindow window{{.title = "Test", .width = 1920, .height = 1080, .mode = WindowMode::Windowed}};
    TRILLION_TEST_CHECK(!window.isOpen());
    TRILLION_TEST_CHECK(window.width() == 1920);
    TRILLION_TEST_CHECK(window.height() == 1080);
    window.open();
    TRILLION_TEST_CHECK(window.isOpen());
    window.pollEvents();
    window.close();
    TRILLION_TEST_CHECK(!window.isOpen());

    bool rejectedInvalidWindow = false;
    try {
        HeadlessWindow invalid{{.title = "Invalid", .width = 0, .height = 720, .mode = WindowMode::Headless}};
    } catch (const std::invalid_argument&) {
        rejectedInvalidWindow = true;
    }
    TRILLION_TEST_CHECK(rejectedInvalidWindow);

    return 0;
}
