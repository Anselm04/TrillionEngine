#pragma once

#include <string_view>

namespace trillion::core {

class Module {
public:
    virtual ~Module() = default;

    [[nodiscard]] virtual std::string_view name() const noexcept = 0;
    virtual void startup() = 0;
    virtual void shutdown() noexcept = 0;
};

} // namespace trillion::core
