#pragma once

#include <string_view>

namespace trillion::core {

enum class ModuleHealth {
    Healthy,
    Degraded,
    Unhealthy
};

class Module {
public:
    virtual ~Module() = default;

    [[nodiscard]] virtual std::string_view name() const noexcept = 0;
    virtual void startup() = 0;
    virtual void shutdown() noexcept = 0;

    // Core-runtime health/watchdog hooks. Existing modules remain healthy
    // unless they explicitly report otherwise.
    [[nodiscard]] virtual ModuleHealth health() const noexcept {
        return ModuleHealth::Healthy;
    }

    // Watchdog faults must be containable by the engine rather than forcing
    // process termination through a noexcept violation.
    virtual void watchdog(double) {}

    // Shutdown stays noexcept so engine destruction remains safe. Modules that
    // encounter an internal shutdown failure can report it here.
    [[nodiscard]] virtual bool shutdownSucceeded() const noexcept {
        return true;
    }
};

} // namespace trillion::core
