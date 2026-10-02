#include "trillion/core/Engine.hpp"

#include <stdexcept>
#include <utility>

namespace trillion::core {

Engine::Engine(EngineConfig config)
    : config_(config),
      fixedDeltaSeconds_(
          config.targetHz == 0
              ? 0.0
              : 1.0 / static_cast<double>(config.targetHz)) {
    if (config_.targetHz == 0) {
        throw std::invalid_argument("targetHz must be greater than zero");
    }
}

Engine::~Engine() {
    stop();
}

void Engine::addModule(std::unique_ptr<Module> module) {
    if (state_ != EngineLifecycleState::Stopped) {
        throw std::logic_error(
            "Cannot add modules unless the engine is fully stopped");
    }
    modules_.add(std::move(module));
}

void Engine::start() {
    if (state_ == EngineLifecycleState::Running) {
        return;
    }
    if (state_ != EngineLifecycleState::Stopped) {
        throw std::logic_error(
            "Engine lifecycle transition already in progress");
    }

    stopRequested_ = false;
    state_ = EngineLifecycleState::Starting;
    try {
        modules_.startupAll();
        lastFailure_.reset();
        state_ = EngineLifecycleState::Running;

        if (stopRequested_) {
            performStop();
        }
    } catch (...) {
        state_ = EngineLifecycleState::Stopped;
        stopRequested_ = false;
        if (modules_.lastShutdownClean()) {
            recordFailure(
                EngineFailureStage::Startup,
                "module startup failed");
        } else {
            recordFailure(
                EngineFailureStage::StartupRollback,
                "module startup failed and rollback was not clean");
        }
        throw;
    }
}

void Engine::stop() noexcept {
    if (state_ == EngineLifecycleState::Stopped ||
        state_ == EngineLifecycleState::Stopping) {
        return;
    }

    if (state_ == EngineLifecycleState::Starting ||
        frameInProgress_) {
        stopRequested_ = true;
        return;
    }

    performStop();
}

void Engine::performStop() noexcept {
    if (state_ != EngineLifecycleState::Running) {
        return;
    }

    state_ = EngineLifecycleState::Stopping;
    const bool clean = modules_.shutdownAll();
    state_ = EngineLifecycleState::Stopped;
    stopRequested_ = false;

    if (!clean) {
        recordFailure(
            EngineFailureStage::Shutdown,
            "one or more modules reported shutdown failure");
    }
}

void Engine::runFrames(
    std::uint64_t frameCount,
    const std::function<void(double)>& update) {
    if (state_ != EngineLifecycleState::Running) {
        throw std::logic_error(
            "Engine must be running before running frames");
    }
    if (frameInProgress_) {
        throw std::logic_error(
            "Nested frame execution is not allowed");
    }
    if (!update) {
        throw std::invalid_argument(
            "Update callback cannot be empty");
    }

    for (std::uint64_t i = 0;
         i < frameCount &&
         state_ == EngineLifecycleState::Running;
         ++i) {
        frameInProgress_ = true;
        modules_.watchdogAll(fixedDeltaSeconds_);

        if (!modules_.allHealthy()) {
            frameInProgress_ = false;
            stopRequested_ = false;

            state_ = EngineLifecycleState::Stopping;
            const bool clean = modules_.shutdownAll();
            state_ = EngineLifecycleState::Stopped;

            recordFailure(
                clean
                    ? EngineFailureStage::Watchdog
                    : EngineFailureStage::Shutdown,
                clean
                    ? "module watchdog reported unhealthy state"
                    : "watchdog stop encountered shutdown failure");
            throw std::runtime_error(
                "Module watchdog reported unhealthy state");
        }

        if (stopRequested_) {
            frameInProgress_ = false;
            performStop();
            break;
        }

        try {
            update(fixedDeltaSeconds_);
        } catch (...) {
            frameInProgress_ = false;
            recordFailure(
                EngineFailureStage::Update,
                "frame update callback failed");

            if (stopRequested_) {
                performStop();
            }
            throw;
        }

        frameInProgress_ = false;
        ++frameNumber_;

        if (stopRequested_) {
            performStop();
            break;
        }
    }
}

bool Engine::running() const noexcept {
    return state_ == EngineLifecycleState::Running;
}

EngineLifecycleState Engine::state() const noexcept {
    return state_;
}

const std::optional<EngineFailure>&
Engine::lastFailure() const noexcept {
    return lastFailure_;
}

std::uint64_t Engine::frameNumber() const noexcept {
    return frameNumber_;
}

double Engine::fixedDeltaSeconds() const noexcept {
    return fixedDeltaSeconds_;
}

ModuleRegistry& Engine::modules() noexcept {
    return modules_;
}

void Engine::recordFailure(
    EngineFailureStage stage,
    std::string_view message) noexcept {
    lastFailure_ = EngineFailure{stage, message};
}

} // namespace trillion::core
