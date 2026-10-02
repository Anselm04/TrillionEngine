#pragma once

#include <string_view>

namespace trillion::core {

class Module {
public:
    virtual ~Module() = default;

    [[nodiscard]] virtual std::string_view name() const noexcept = 0;
    virtual void startup() = 0;
    virtual void shutdown() noexcept = 0;

    // Shutdown stays noexcept so engine destruction remains safe. Modules that
    // encounter an internal shutdown failure can report it here.
    [[nodiscard]] virtual bool shutdownSucceeded() const noexcept {
        return true;
    }
};

} // namespace trillion::core
