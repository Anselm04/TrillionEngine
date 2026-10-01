#include "trillion/core/ModuleRegistry.hpp"

#include <stdexcept>
#include <utility>

namespace trillion::core {

void ModuleRegistry::add(std::unique_ptr<Module> module) {
    if (!module) {
        throw std::invalid_argument("Cannot register a null module");
    }

    const std::string key{module->name()};
    if (key.empty()) {
        throw std::invalid_argument("Module name cannot be empty");
    }
    if (index_.contains(key)) {
        throw std::invalid_argument("Module already registered: " + key);
    }

    Module* raw = module.get();
    modules_.push_back(std::move(module));
    index_.emplace(key, raw);
}

void ModuleRegistry::startupAll() {
    std::size_t started = 0;
    try {
        for (; started < modules_.size(); ++started) {
            modules_[started]->startup();
        }
    } catch (...) {
        while (started > 0) {
            --started;
            modules_[started]->shutdown();
        }
        throw;
    }
}

void ModuleRegistry::shutdownAll() noexcept {
    for (auto it = modules_.rbegin(); it != modules_.rend(); ++it) {
        (*it)->shutdown();
    }
}

Module* ModuleRegistry::find(std::string_view name) noexcept {
    const auto it = index_.find(std::string{name});
    return it == index_.end() ? nullptr : it->second;
}

std::size_t ModuleRegistry::size() const noexcept {
    return modules_.size();
}

} // namespace trillion::core
