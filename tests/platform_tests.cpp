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
    TRILLION_TEST_CHECK(!input.pressed(Key::W));
    TRILLION_TEST_CHECK(!input.released(Key::W));
    input.beginFrame();
    input.setKey(Key::W, true);
    TRILLION_TEST_CHECK(input.down(Key::W));
    TRILLION_TEST_CHECK(input.pressed(Key::W));
    TRILLION_TEST_CHECK(!input.released(Key::W));
    input.setKey(Key::W, true); // Repeated OS key event is not a new edge.
    input.beginFrame();
    TRILLION_TEST_CHECK(input.down(Key::W));
    TRILLION_TEST_CHECK(!input.pressed(Key::W));
    input.setKey(Key::W, false);
    TRILLION_TEST_CHECK(!input.down(Key::W));
    TRILLION_TEST_CHECK(input.released(Key::W));
    input.beginFrame();
    TRILLION_TEST_CHECK(!input.released(Key::W));

    // Multiple transitions in one frame are observable.
    input.setKey(Key::A, true);
    input.setKey(Key::A, false);
    TRILLION_TEST_CHECK(input.pressed(Key::A));
    TRILLION_TEST_CHECK(input.released(Key::A));

    // Unknown and out-of-range keys never create input state.
    input.setKey(Key::Unknown, true);
    input.setKey(static_cast<Key>(65535), true);
    TRILLION_TEST_CHECK(!input.down(Key::Unknown));
    TRILLION_TEST_CHECK(!input.pressed(Key::Unknown));
    TRILLION_TEST_CHECK(!input.released(Key::Unknown));

    input.setKey(Key::S, true);
    input.clear();
    TRILLION_TEST_CHECK(!input.down(Key::S));
    TRILLION_TEST_CHECK(!input.pressed(Key::S));
    TRILLION_TEST_CHECK(!input.released(Key::S));
    TRILLION_TEST_CHECK(!input.pressed(Key::A));
    TRILLION_TEST_CHECK(!input.released(Key::A));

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
