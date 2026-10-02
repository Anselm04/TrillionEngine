#pragma once

#include "trillion/core/ModuleRegistry.hpp"

#include <cstddef>
#include <cstdint>
#include <exception>
#include <functional>
#include <memory>
#include <optional>
#include <string_view>

namespace trillion::core {

struct EngineConfig {
    std::uint32_t targetHz{60};
};

enum class EngineLifecycleState : std::uint8_t {
    Stopped,
    Starting,
    Running,
    Stopping
};

enum class EngineFailureStage : std::uint8_t {
    Startup,
    StartupRollback,
    Shutdown,
    Update
};

struct EngineFailure {
    EngineFailureStage stage{EngineFailureStage::Startup};
    std::string_view message;
    std::string_view moduleName;
    std::string_view relatedModuleName;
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
    [[nodiscard]] EngineLifecycleState state() const noexcept;
    [[nodiscard]] const std::optional<EngineFailure>&
    lastFailure() const noexcept;
    [[nodiscard]] std::exception_ptr lastException() const noexcept;
    [[nodiscard]] std::uint64_t frameNumber() const noexcept;
    [[nodiscard]] double fixedDeltaSeconds() const noexcept;
    [[nodiscard]] std::size_t moduleCount() const noexcept;
    [[nodiscard]] const Module*
    findModule(std::string_view name) const noexcept;

private:
    void performStop() noexcept;

    void recordFailure(
        EngineFailureStage stage,
        std::string_view message,
        std::string_view moduleName = {},
        std::string_view relatedModuleName = {}) noexcept;

    EngineConfig config_;
    ModuleRegistry modules_;
    EngineLifecycleState state_{EngineLifecycleState::Stopped};
    std::optional<EngineFailure> lastFailure_;
    std::exception_ptr lastException_;
    std::uint64_t frameNumber_{0};
    double fixedDeltaSeconds_{0.0};
    bool stopRequested_{false};
    bool frameInProgress_{false};
};

} // namespace trillion::core
