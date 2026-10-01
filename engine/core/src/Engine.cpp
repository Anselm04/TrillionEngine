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
    if (running_) {
        throw std::logic_error("Cannot add modules after engine startup");
    }
    modules_.add(std::move(module));
}

void Engine::start() {
    if (running_) {
        return;
    }
    modules_.startupAll();
    running_ = true;
}

void Engine::stop() noexcept {
    if (!running_) {
        return;
    }
    modules_.shutdownAll();
    running_ = false;
}

void Engine::runFrames(std::uint64_t frameCount,
                       const std::function<void(double)>& update) {
    if (!running_) {
        throw std::logic_error("Engine must be started before running frames");
    }
    if (!update) {
        throw std::invalid_argument("Update callback cannot be empty");
    }

    const double fixedDeltaSeconds = 1.0 / static_cast<double>(config_.targetHz);
    for (std::uint64_t i = 0; i < frameCount && running_; ++i) {
        update(fixedDeltaSeconds);
        ++frameNumber_;
    }
}

bool Engine::running() const noexcept {
    return running_;
}

std::uint64_t Engine::frameNumber() const noexcept {
    return frameNumber_;
}

ModuleRegistry& Engine::modules() noexcept {
    return modules_;
}

} // namespace trillion::core
