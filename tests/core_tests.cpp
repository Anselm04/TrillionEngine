#include "trillion/core/Engine.hpp"
#include "TestSupport.hpp"
#include "trillion/core/Module.hpp"

#include <memory>
#include <stdexcept>
#include <string_view>

namespace {

struct Probe final : trillion::core::Module {
    bool started{false};
    bool stopped{false};

    [[nodiscard]] std::string_view name() const noexcept override { return "Probe"; }
    void startup() override { started = true; }
    void shutdown() noexcept override { stopped = true; }
};

} // namespace

int main() {
    using trillion::core::Engine;

    bool rejectedZeroHz = false;
    try {
        Engine invalid{{.targetHz = 0}};
    } catch (const std::invalid_argument&) {
        rejectedZeroHz = true;
    }
    TRILLION_TEST_CHECK(rejectedZeroHz);

    Engine engine{{.targetHz = 120}};
    auto probe = std::make_unique<Probe>();
    Probe* raw = probe.get();

    engine.addModule(std::move(probe));
    TRILLION_TEST_CHECK(engine.modules().size() == 1);
    TRILLION_TEST_CHECK(engine.modules().find("Probe") == raw);

    engine.start();
    TRILLION_TEST_CHECK(engine.running());
    TRILLION_TEST_CHECK(raw->started);

    double observedDt = 0.0;
    engine.runFrames(5, [&](double dt) { observedDt = dt; });
    TRILLION_TEST_CHECK(engine.frameNumber() == 5);
    TRILLION_TEST_CHECK(observedDt > 0.008 && observedDt < 0.009);

    bool refusedLateModule = false;
    try {
        engine.addModule(std::make_unique<Probe>());
    } catch (const std::logic_error&) {
        refusedLateModule = true;
    }
    TRILLION_TEST_CHECK(refusedLateModule);

    engine.stop();
    TRILLION_TEST_CHECK(!engine.running());
    TRILLION_TEST_CHECK(raw->stopped);

    return 0;
}
