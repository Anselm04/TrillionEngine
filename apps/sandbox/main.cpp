#include "trillion/core/Engine.hpp"
#include "trillion/core/Module.hpp"
#include "trillion/core/Version.hpp"
#include "trillion/platform/Clock.hpp"
#include "trillion/platform/HeadlessWindow.hpp"
#include "trillion/platform/InputState.hpp"

#include <iostream>
#include <memory>
#include <string_view>

namespace {

class DiagnosticsModule final : public trillion::core::Module {
public:
    [[nodiscard]] std::string_view name() const noexcept override {
        return "Diagnostics";
    }

    void startup() override {
        std::cout << "[Diagnostics] online\n";
    }

    void shutdown() noexcept override {
        std::cout << "[Diagnostics] offline\n";
    }
};

} // namespace

int main() {
    using namespace trillion::core;
    using namespace trillion::platform;

    std::cout << kEngineName << " " << kVersion << "\n";

    HeadlessWindow window{{.title = "Trillion Sandbox", .width = 1280, .height = 720, .mode = WindowMode::Headless}};
    window.open();
    std::cout << "[Platform] headless surface " << window.width() << "x" << window.height() << "\n";

    InputState input;
    Clock clock;

    Engine engine{{.targetHz = 60}};
    engine.addModule(std::make_unique<DiagnosticsModule>());
    engine.start();

    engine.runFrames(3, [&](double dt) {
        window.pollEvents();
        std::cout << "frame dt=" << dt << "s, wall=" << clock.tickSeconds() << "s\n";
        input.clear();
    });

    engine.stop();
    window.close();
    return 0;
}
