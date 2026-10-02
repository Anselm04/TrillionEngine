#include "trillion/core/Engine.hpp"
#include "TestSupport.hpp"
#include "trillion/core/Module.hpp"

#include <cstdint>
#include <memory>
#include <stdexcept>
#include <string_view>
#include <type_traits>
#include <utility>
#include <vector>

namespace {

static_assert(
    !std::is_default_constructible_v<trillion::core::ModuleRegistry>);
static_assert(std::is_same_v<
    decltype(std::declval<const trillion::core::Engine&>().findModule(
        std::declval<std::string_view>())),
    const trillion::core::Module*>);

struct Probe final : trillion::core::Module {
    bool started{false};
    bool stopped{false};
    std::uint32_t startupCount{0};
    std::uint32_t shutdownCount{0};

    [[nodiscard]] std::string_view name() const noexcept override {
        return "Probe";
    }

    void startup() override {
        started = true;
        stopped = false;
        ++startupCount;
    }

    void shutdown() noexcept override {
        stopped = true;
        ++shutdownCount;
    }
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

struct FlakyStartupProbe final : trillion::core::Module {
    std::uint32_t startupAttempts{0};
    std::uint32_t shutdownCalls{0};

    [[nodiscard]] std::string_view name() const noexcept override {
        return "FlakyStartupProbe";
    }

    void startup() override {
        ++startupAttempts;
        if (startupAttempts == 1) {
            throw std::runtime_error("first startup attempt fails");
        }
    }

    void shutdown() noexcept override {
        ++shutdownCalls;
    }
};

struct DirtyRollbackProbe final : trillion::core::Module {
    bool started{false};
    bool shutdownAttempted{false};

    [[nodiscard]] std::string_view name() const noexcept override {
        return "DirtyRollbackProbe";
    }

    void startup() override {
        started = true;
    }

    void shutdown() noexcept override {
        shutdownAttempted = true;
    }

    [[nodiscard]] bool shutdownSucceeded() const noexcept override {
        return false;
    }
};

struct DirtyShutdownProbe final : trillion::core::Module {
    [[nodiscard]] std::string_view name() const noexcept override {
        return "DirtyShutdownProbe";
    }

    void startup() override {}
    void shutdown() noexcept override {}

    [[nodiscard]] bool shutdownSucceeded() const noexcept override {
        return false;
    }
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

struct StopDuringStartupProbe final : trillion::core::Module {
    trillion::core::Engine& engine;
    std::uint32_t shutdownCalls{0};

    explicit StopDuringStartupProbe(trillion::core::Engine& owner)
        : engine(owner) {}

    [[nodiscard]] std::string_view name() const noexcept override {
        return "StopDuringStartupProbe";
    }

    void startup() override {
        engine.stop();
    }

    void shutdown() noexcept override {
        ++shutdownCalls;
    }
};

struct ShutdownTimingProbe final : trillion::core::Module {
    bool& callbackActive;
    bool shutdownDuringCallback{false};
    std::uint32_t shutdownCalls{0};

    explicit ShutdownTimingProbe(bool& active)
        : callbackActive(active) {}

    [[nodiscard]] std::string_view name() const noexcept override {
        return "ShutdownTimingProbe";
    }

    void startup() override {}

    void shutdown() noexcept override {
        shutdownDuringCallback =
            shutdownDuringCallback || callbackActive;
        ++shutdownCalls;
    }
};

struct OrderedProbe final : trillion::core::Module {
    std::string_view moduleName;
    int id;
    std::vector<int>& shutdownOrder;

    OrderedProbe(
        std::string_view name,
        int value,
        std::vector<int>& order)
        : moduleName(name),
          id(value),
          shutdownOrder(order) {}

    [[nodiscard]] std::string_view name() const noexcept override {
        return moduleName;
    }

    void startup() override {}

    void shutdown() noexcept override {
        shutdownOrder.push_back(id);
    }
};

} // namespace

int main() {
    using trillion::core::Engine;
    using trillion::core::EngineFailureStage;
    using trillion::core::EngineLifecycleState;

    bool rejectedZeroHz = false;
    try {
        Engine invalid{{.targetHz = 0}};
    } catch (const std::invalid_argument&) {
        rejectedZeroHz = true;
    }
    TRILLION_TEST_CHECK(rejectedZeroHz);

    Engine engine{{.targetHz = 120}};
    TRILLION_TEST_CHECK(
        engine.state() == EngineLifecycleState::Stopped);
    TRILLION_TEST_CHECK(!engine.lastFailure().has_value());
    TRILLION_TEST_CHECK(
        engine.fixedDeltaSeconds() ==
        1.0 / static_cast<double>(120));

    auto probe = std::make_unique<Probe>();
    Probe* raw = probe.get();

    engine.addModule(std::move(probe));
    TRILLION_TEST_CHECK(engine.moduleCount() == 1);
    TRILLION_TEST_CHECK(engine.findModule("Probe") == raw);

    engine.start();
    TRILLION_TEST_CHECK(engine.running());
    TRILLION_TEST_CHECK(
        engine.state() == EngineLifecycleState::Running);
    TRILLION_TEST_CHECK(raw->started);
    TRILLION_TEST_CHECK(raw->startupCount == 1);

    const double expectedDt = engine.fixedDeltaSeconds();
    std::uint64_t deterministicFrames = 0;
    engine.runFrames(256, [&](double dt) {
        TRILLION_TEST_CHECK(dt == expectedDt);
        ++deterministicFrames;
    });
    TRILLION_TEST_CHECK(deterministicFrames == 256);
    TRILLION_TEST_CHECK(engine.frameNumber() == 256);

    bool refusedLateModule = false;
    try {
        engine.addModule(std::make_unique<Probe>());
    } catch (const std::logic_error&) {
        refusedLateModule = true;
    }
    TRILLION_TEST_CHECK(refusedLateModule);

    engine.stop();
    TRILLION_TEST_CHECK(!engine.running());
    TRILLION_TEST_CHECK(
        engine.state() == EngineLifecycleState::Stopped);
    TRILLION_TEST_CHECK(raw->stopped);
    TRILLION_TEST_CHECK(raw->shutdownCount == 1);

    // Repeated stop is idempotent and restart reuses the same validated
    // runtime configuration without changing the fixed-step delta.
    engine.stop();
    TRILLION_TEST_CHECK(raw->shutdownCount == 1);

    engine.start();
    TRILLION_TEST_CHECK(engine.running());
    TRILLION_TEST_CHECK(raw->startupCount == 2);
    TRILLION_TEST_CHECK(
        engine.fixedDeltaSeconds() == expectedDt);
    TRILLION_TEST_CHECK(!engine.lastFailure().has_value());

    engine.runFrames(1, [&](double dt) {
        TRILLION_TEST_CHECK(dt == expectedDt);
    });
    TRILLION_TEST_CHECK(engine.frameNumber() == 257);
    engine.stop();
    TRILLION_TEST_CHECK(raw->shutdownCount == 2);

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
        TRILLION_TEST_CHECK(
            failingEngine.state() == EngineLifecycleState::Stopped);
        TRILLION_TEST_CHECK(rollbackRaw->started);
        TRILLION_TEST_CHECK(rollbackRaw->stopped);
        TRILLION_TEST_CHECK(
            failingEngine.lastFailure().has_value());
        TRILLION_TEST_CHECK(
            failingEngine.lastFailure()->stage ==
            EngineFailureStage::Startup);
        TRILLION_TEST_CHECK(
            failingEngine.lastFailure()->moduleName ==
            "FailingProbe");
        TRILLION_TEST_CHECK(
            failingEngine.lastFailure()->relatedModuleName.empty());
        TRILLION_TEST_CHECK(
            failingEngine.lastException() != nullptr);

        bool rethrewStartupCause = false;
        try {
            std::rethrow_exception(
                failingEngine.lastException());
        } catch (const std::runtime_error&) {
            rethrewStartupCause = true;
        }
        TRILLION_TEST_CHECK(rethrewStartupCause);

        bool acceptedModuleAfterFailedStartup = true;
        try {
            failingEngine.addModule(
                std::make_unique<ReentrantRegistrationProbe>(
                    failingEngine));
        } catch (...) {
            acceptedModuleAfterFailedStartup = false;
        }
        TRILLION_TEST_CHECK(acceptedModuleAfterFailedStartup);
    }

    {
        Engine dirtyRollbackEngine;
        auto dirty = std::make_unique<DirtyRollbackProbe>();
        DirtyRollbackProbe* dirtyRaw = dirty.get();
        dirtyRollbackEngine.addModule(std::move(dirty));
        dirtyRollbackEngine.addModule(
            std::make_unique<FailingProbe>());

        bool startupFailed = false;
        try {
            dirtyRollbackEngine.start();
        } catch (const std::runtime_error&) {
            startupFailed = true;
        }

        TRILLION_TEST_CHECK(startupFailed);
        TRILLION_TEST_CHECK(dirtyRaw->started);
        TRILLION_TEST_CHECK(dirtyRaw->shutdownAttempted);
        TRILLION_TEST_CHECK(
            dirtyRollbackEngine.lastFailure().has_value());
        TRILLION_TEST_CHECK(
            dirtyRollbackEngine.lastFailure()->stage ==
            EngineFailureStage::StartupRollback);
        TRILLION_TEST_CHECK(
            dirtyRollbackEngine.lastFailure()->moduleName ==
            "FailingProbe");
        TRILLION_TEST_CHECK(
            dirtyRollbackEngine.lastFailure()->relatedModuleName ==
            "DirtyRollbackProbe");
    }

    {
        Engine dirtyShutdownEngine;
        dirtyShutdownEngine.addModule(
            std::make_unique<DirtyShutdownProbe>());
        dirtyShutdownEngine.start();
        dirtyShutdownEngine.stop();

        TRILLION_TEST_CHECK(
            dirtyShutdownEngine.state() ==
            EngineLifecycleState::Stopped);
        TRILLION_TEST_CHECK(
            dirtyShutdownEngine.lastFailure().has_value());
        TRILLION_TEST_CHECK(
            dirtyShutdownEngine.lastFailure()->stage ==
            EngineFailureStage::Shutdown);
        TRILLION_TEST_CHECK(
            dirtyShutdownEngine.lastFailure()->moduleName ==
            "DirtyShutdownProbe");
        TRILLION_TEST_CHECK(
            dirtyShutdownEngine.lastException() == nullptr);
    }

    {
        Engine recoveryEngine;
        auto flaky = std::make_unique<FlakyStartupProbe>();
        FlakyStartupProbe* flakyRaw = flaky.get();
        recoveryEngine.addModule(std::move(flaky));

        bool firstStartFailed = false;
        try {
            recoveryEngine.start();
        } catch (const std::runtime_error&) {
            firstStartFailed = true;
        }

        TRILLION_TEST_CHECK(firstStartFailed);
        TRILLION_TEST_CHECK(
            recoveryEngine.lastFailure().has_value());
        TRILLION_TEST_CHECK(
            recoveryEngine.lastException() != nullptr);
        TRILLION_TEST_CHECK(flakyRaw->startupAttempts == 1);

        recoveryEngine.start();
        TRILLION_TEST_CHECK(recoveryEngine.running());
        TRILLION_TEST_CHECK(flakyRaw->startupAttempts == 2);
        TRILLION_TEST_CHECK(
            !recoveryEngine.lastFailure().has_value());
        TRILLION_TEST_CHECK(
            recoveryEngine.lastException() == nullptr);
        recoveryEngine.stop();
        TRILLION_TEST_CHECK(flakyRaw->shutdownCalls == 1);
    }

    {
        Engine reentrantEngine;
        auto reentrant =
            std::make_unique<ReentrantRegistrationProbe>(
                reentrantEngine);
        ReentrantRegistrationProbe* reentrantRaw =
            reentrant.get();
        reentrantEngine.addModule(std::move(reentrant));

        reentrantEngine.start();
        TRILLION_TEST_CHECK(reentrantEngine.running());
        TRILLION_TEST_CHECK(
            reentrantRaw->registrationRejected);
        TRILLION_TEST_CHECK(
            reentrantEngine.moduleCount() == 1);
        reentrantEngine.stop();
    }

    {
        Engine zeroFrameEngine;
        zeroFrameEngine.start();

        bool callbackCalled = false;
        zeroFrameEngine.runFrames(
            0,
            [&](double) {
                callbackCalled = true;
            });

        TRILLION_TEST_CHECK(!callbackCalled);
        TRILLION_TEST_CHECK(zeroFrameEngine.running());
        TRILLION_TEST_CHECK(zeroFrameEngine.frameNumber() == 0);
        zeroFrameEngine.stop();
    }

    {
        Engine nestedFrameEngine;
        nestedFrameEngine.start();

        bool nestedRejected = false;
        nestedFrameEngine.runFrames(
            1,
            [&](double) {
                try {
                    nestedFrameEngine.runFrames(
                        1,
                        [](double) {});
                } catch (const std::logic_error&) {
                    nestedRejected = true;
                }
            });

        TRILLION_TEST_CHECK(nestedRejected);
        TRILLION_TEST_CHECK(nestedFrameEngine.running());
        TRILLION_TEST_CHECK(nestedFrameEngine.frameNumber() == 1);
        nestedFrameEngine.stop();
    }

    {
        Engine callbackEngine;
        callbackEngine.start();

        bool callbackFailed = false;
        try {
            callbackEngine.runFrames(1, [](double) {
                throw std::runtime_error(
                    "intentional frame failure");
            });
        } catch (const std::runtime_error&) {
            callbackFailed = true;
        }

        TRILLION_TEST_CHECK(callbackFailed);
        TRILLION_TEST_CHECK(callbackEngine.running());
        TRILLION_TEST_CHECK(
            callbackEngine.frameNumber() == 0);
        TRILLION_TEST_CHECK(
            callbackEngine.lastFailure().has_value());
        TRILLION_TEST_CHECK(
            callbackEngine.lastFailure()->stage ==
            EngineFailureStage::Update);
        TRILLION_TEST_CHECK(
            callbackEngine.lastException() != nullptr);

        bool rethrewUpdateCause = false;
        try {
            std::rethrow_exception(
                callbackEngine.lastException());
        } catch (const std::runtime_error&) {
            rethrewUpdateCause = true;
        }
        TRILLION_TEST_CHECK(rethrewUpdateCause);
        callbackEngine.stop();
    }

    {
        Engine startupStopEngine;
        auto stopDuringStartup =
            std::make_unique<StopDuringStartupProbe>(
                startupStopEngine);
        StopDuringStartupProbe* startupStopRaw =
            stopDuringStartup.get();
        startupStopEngine.addModule(
            std::move(stopDuringStartup));

        startupStopEngine.start();

        TRILLION_TEST_CHECK(!startupStopEngine.running());
        TRILLION_TEST_CHECK(
            startupStopEngine.state() ==
            EngineLifecycleState::Stopped);
        TRILLION_TEST_CHECK(
            startupStopRaw->shutdownCalls == 1);
        TRILLION_TEST_CHECK(
            !startupStopEngine.lastFailure().has_value());
    }

    {
        bool callbackActive = false;
        Engine callbackStopEngine;
        auto timing =
            std::make_unique<ShutdownTimingProbe>(
                callbackActive);
        ShutdownTimingProbe* timingRaw = timing.get();
        callbackStopEngine.addModule(std::move(timing));
        callbackStopEngine.start();

        callbackStopEngine.runFrames(
            8,
            [&](double) {
                callbackActive = true;
                callbackStopEngine.stop();
                TRILLION_TEST_CHECK(
                    callbackStopEngine.running());
                TRILLION_TEST_CHECK(
                    timingRaw->shutdownCalls == 0);
                callbackActive = false;
            });

        TRILLION_TEST_CHECK(!callbackStopEngine.running());
        TRILLION_TEST_CHECK(
            callbackStopEngine.frameNumber() == 1);
        TRILLION_TEST_CHECK(
            timingRaw->shutdownCalls == 1);
        TRILLION_TEST_CHECK(
            !timingRaw->shutdownDuringCallback);
    }

    {
        std::vector<int> shutdownOrder;
        Engine orderedEngine;
        orderedEngine.addModule(
            std::make_unique<OrderedProbe>(
                "First",
                1,
                shutdownOrder));
        orderedEngine.addModule(
            std::make_unique<OrderedProbe>(
                "Second",
                2,
                shutdownOrder));
        orderedEngine.addModule(
            std::make_unique<OrderedProbe>(
                "Third",
                3,
                shutdownOrder));

        orderedEngine.start();
        orderedEngine.stop();

        TRILLION_TEST_CHECK(shutdownOrder.size() == 3);
        TRILLION_TEST_CHECK(shutdownOrder[0] == 3);
        TRILLION_TEST_CHECK(shutdownOrder[1] == 2);
        TRILLION_TEST_CHECK(shutdownOrder[2] == 1);
    }

    return 0;
}
