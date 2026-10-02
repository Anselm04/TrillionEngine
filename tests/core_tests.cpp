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

struct FailingProbe final : trillion::core::Module {
    [[nodiscard]] std::string_view name() const noexcept override {
        return "FailingProbe";
    }

    void startup() override {
        throw std::runtime_error("intentional startup failure");
    }

    void shutdown() noexcept override {}
};

struct ReentrantRegistrationProbe final : trillion::core::Module {
    trillion::core::Engine& engine;
    bool registrationRejected{false};

    explicit ReentrantRegistrationProbe(trillion::core::Engine& owner)
        : engine(owner) {}

    [[nodiscard]] std::string_view name() const noexcept override {
        return "ReentrantRegistrationProbe";
    }

    void startup() override {
        try {
            engine.addModule(std::make_unique<FailingProbe>());
        } catch (const std::logic_error&) {
            registrationRejected = true;
        }
    }

    void shutdown() noexcept override {}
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

    engine.stop();
    TRILLION_TEST_CHECK(!engine.running());

    {
        Engine failingEngine;
        auto rollbackProbe = std::make_unique<Probe>();
        Probe* rollbackRaw = rollbackProbe.get();
        failingEngine.addModule(std::move(rollbackProbe));
        failingEngine.addModule(std::make_unique<FailingProbe>());

        bool startupFailed = false;
        try {
            failingEngine.start();
        } catch (const std::runtime_error&) {
            startupFailed = true;
        }

        TRILLION_TEST_CHECK(startupFailed);
        TRILLION_TEST_CHECK(!failingEngine.running());
        TRILLION_TEST_CHECK(rollbackRaw->started);
        TRILLION_TEST_CHECK(rollbackRaw->stopped);

        bool acceptedModuleAfterFailedStartup = true;
        try {
            failingEngine.addModule(
                std::make_unique<ReentrantRegistrationProbe>(failingEngine));
        } catch (...) {
            acceptedModuleAfterFailedStartup = false;
        }
        TRILLION_TEST_CHECK(acceptedModuleAfterFailedStartup);
    }

    {
        Engine reentrantEngine;
        auto reentrant =
            std::make_unique<ReentrantRegistrationProbe>(reentrantEngine);
        ReentrantRegistrationProbe* reentrantRaw = reentrant.get();
        reentrantEngine.addModule(std::move(reentrant));

        reentrantEngine.start();
        TRILLION_TEST_CHECK(reentrantEngine.running());
        TRILLION_TEST_CHECK(reentrantRaw->registrationRejected);
        TRILLION_TEST_CHECK(reentrantEngine.modules().size() == 1);
        reentrantEngine.stop();
    }

    {
        Engine callbackEngine;
        callbackEngine.start();

        bool callbackFailed = false;
        try {
            callbackEngine.runFrames(1, [](double) {
                throw std::runtime_error("intentional frame failure");
            });
        } catch (const std::runtime_error&) {
            callbackFailed = true;
        }

        TRILLION_TEST_CHECK(callbackFailed);
        TRILLION_TEST_CHECK(callbackEngine.running());
        TRILLION_TEST_CHECK(callbackEngine.frameNumber() == 0);
        callbackEngine.stop();
    }

    return 0;
}
