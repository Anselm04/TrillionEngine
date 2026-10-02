#pragma once

#include "trillion/core/Module.hpp"

#include <cstddef>
#include <memory>
#include <string>
#include <string_view>
#include <unordered_map>
#include <vector>

namespace trillion::core {

class ModuleRegistry {
public:
    void add(std::unique_ptr<Module> module);
    void startupAll();
    [[nodiscard]] bool shutdownAll() noexcept;

    void watchdogAll(double fixedDeltaSeconds) noexcept;
    [[nodiscard]] bool allHealthy() const noexcept;
    [[nodiscard]] bool lastShutdownClean() const noexcept;

    [[nodiscard]] Module* find(std::string_view name) noexcept;
    [[nodiscard]] std::size_t size() const noexcept;

private:
    std::vector<std::unique_ptr<Module>> modules_;
    std::unordered_map<std::string, Module*> index_;
    bool lastShutdownClean_{true};
};

} // namespace trillion::core
