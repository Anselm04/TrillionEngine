#include "trillion/core/Engine.hpp"
#include "trillion/core/Module.hpp"
#include "trillion/core/Version.hpp"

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

    std::cout << kEngineName << " " << kVersion << "\n";

    Engine engine{{.targetHz = 60}};
    engine.addModule(std::make_unique<DiagnosticsModule>());
    engine.start();

    engine.runFrames(3, [](double dt) {
        std::cout << "frame dt=" << dt << "s\n";
    });

    engine.stop();
    return 0;
}
