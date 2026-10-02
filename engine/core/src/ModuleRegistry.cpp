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
    lastShutdownClean_ = true;

    std::size_t started = 0;
    try {
        for (; started < modules_.size(); ++started) {
            modules_[started]->startup();
        }
    } catch (...) {
        bool rollbackClean = true;
        while (started > 0) {
            --started;
            modules_[started]->shutdown();
            rollbackClean =
                modules_[started]->shutdownSucceeded() &&
                rollbackClean;
        }
        lastShutdownClean_ = rollbackClean;
        throw;
    }
}

bool ModuleRegistry::shutdownAll() noexcept {
    bool clean = true;
    for (auto it = modules_.rbegin(); it != modules_.rend(); ++it) {
        (*it)->shutdown();
        clean = (*it)->shutdownSucceeded() && clean;
    }

    lastShutdownClean_ = clean;
    return clean;
}

void ModuleRegistry::watchdogAll(double fixedDeltaSeconds) noexcept {
    for (const auto& module : modules_) {
        module->watchdog(fixedDeltaSeconds);
    }
}

bool ModuleRegistry::allHealthy() const noexcept {
    for (const auto& module : modules_) {
        if (module->health() == ModuleHealth::Unhealthy) {
            return false;
        }
    }
    return true;
}

bool ModuleRegistry::lastShutdownClean() const noexcept {
    return lastShutdownClean_;
}

Module* ModuleRegistry::find(std::string_view name) noexcept {
    const auto it = index_.find(std::string{name});
    return it == index_.end() ? nullptr : it->second;
}

std::size_t ModuleRegistry::size() const noexcept {
    return modules_.size();
}

} // namespace trillion::core
