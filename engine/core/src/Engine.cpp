#include "trillion/core/Engine.hpp"

#include <stdexcept>
#include <utility>

namespace trillion::core {

Engine::Engine(EngineConfig config) : config_(config) {
    if (config_.targetHz == 0) {
        throw std::invalid_argument("targetHz must be greater than zero");
    }
}

Engine::~Engine() {
    stop();
}

void Engine::addModule(std::unique_ptr<Module> module) {
    if (state_ != LifecycleState::Stopped) {
        throw std::logic_error(
            "Cannot add modules unless the engine is fully stopped");
    }
    modules_.add(std::move(module));
}

void Engine::start() {
    if (state_ == LifecycleState::Running) {
        return;
    }
    if (state_ != LifecycleState::Stopped) {
        throw std::logic_error("Engine lifecycle transition already in progress");
    }

    state_ = LifecycleState::Starting;
    try {
        modules_.startupAll();
        state_ = LifecycleState::Running;
    } catch (...) {
        state_ = LifecycleState::Stopped;
        throw;
    }
}

void Engine::stop() noexcept {
    if (state_ != LifecycleState::Running) {
        return;
    }

    state_ = LifecycleState::Stopping;
    modules_.shutdownAll();
    state_ = LifecycleState::Stopped;
}

void Engine::runFrames(std::uint64_t frameCount,
                       const std::function<void(double)>& update) {
    if (state_ != LifecycleState::Running) {
        throw std::logic_error("Engine must be running before running frames");
    }
    if (!update) {
        throw std::invalid_argument("Update callback cannot be empty");
    }

    const double fixedDeltaSeconds = 1.0 / static_cast<double>(config_.targetHz);
    for (std::uint64_t i = 0;
         i < frameCount && state_ == LifecycleState::Running;
         ++i) {
        update(fixedDeltaSeconds);
        ++frameNumber_;
    }
}

bool Engine::running() const noexcept {
    return state_ == LifecycleState::Running;
}

std::uint64_t Engine::frameNumber() const noexcept {
    return frameNumber_;
}

ModuleRegistry& Engine::modules() noexcept {
    return modules_;
}

} // namespace trillion::core
