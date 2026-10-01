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
    void shutdownAll() noexcept;

    [[nodiscard]] Module* find(std::string_view name) noexcept;
    [[nodiscard]] std::size_t size() const noexcept;

private:
    std::vector<std::unique_ptr<Module>> modules_;
    std::unordered_map<std::string, Module*> index_;
};

} // namespace trillion::core
