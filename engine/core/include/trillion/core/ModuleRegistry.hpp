#pragma once

#include "trillion/core/Module.hpp"

#include <cstddef>
#include <memory>
#include <string>
#include <string_view>
#include <unordered_map>
#include <vector>

namespace trillion::core {

class Engine;

class ModuleRegistry {
public:
    [[nodiscard]] const Module* find(std::string_view name) const noexcept;
    [[nodiscard]] std::size_t size() const noexcept;

private:
    friend class Engine;

    ModuleRegistry() = default;

    void add(std::unique_ptr<Module> module);
    void startupAll();
    [[nodiscard]] bool shutdownAll() noexcept;

    [[nodiscard]] bool lastShutdownClean() const noexcept;

    [[nodiscard]] std::string_view
    lastStartupFailureModuleName() const noexcept;

    [[nodiscard]] std::string_view
    lastShutdownFailureModuleName() const noexcept;

    std::vector<std::unique_ptr<Module>> modules_;
    std::unordered_map<std::string, Module*> index_;
    bool lastShutdownClean_{true};
    Module* lastStartupFailureModule_{nullptr};
    Module* lastShutdownFailureModule_{nullptr};
};

} // namespace trillion::core
