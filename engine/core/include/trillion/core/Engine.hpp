#pragma once

#include "trillion/core/ModuleRegistry.hpp"

#include <cstdint>
#include <functional>
#include <memory>

namespace trillion::core {

struct EngineConfig {
    std::uint32_t targetHz{60};
};

class Engine final {
public:
    explicit Engine(EngineConfig config = {});
    ~Engine();

    Engine(const Engine&) = delete;
    Engine& operator=(const Engine&) = delete;
    Engine(Engine&&) = delete;
    Engine& operator=(Engine&&) = delete;

    void addModule(std::unique_ptr<Module> module);
    void start();
    void stop() noexcept;

    void runFrames(std::uint64_t frameCount,
                   const std::function<void(double)>& update);

    [[nodiscard]] bool running() const noexcept;
    [[nodiscard]] std::uint64_t frameNumber() const noexcept;
    [[nodiscard]] ModuleRegistry& modules() noexcept;

private:
    enum class LifecycleState : std::uint8_t {
        Stopped,
        Starting,
        Running,
        Stopping
    };

    EngineConfig config_;
    ModuleRegistry modules_;
    LifecycleState state_{LifecycleState::Stopped};
    std::uint64_t frameNumber_{0};
};

} // namespace trillion::core
