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
    lastStartupFailureModule_ = nullptr;
    lastShutdownFailureModule_ = nullptr;
    lastWatchdogFailureModule_ = nullptr;

    std::size_t started = 0;
    try {
        for (; started < modules_.size(); ++started) {
            modules_[started]->startup();
        }
    } catch (...) {
        lastStartupFailureModule_ = modules_[started].get();

        bool rollbackClean = true;
        while (started > 0) {
            --started;
            modules_[started]->shutdown();
            if (!modules_[started]->shutdownSucceeded()) {
                rollbackClean = false;
                if (lastShutdownFailureModule_ == nullptr) {
                    lastShutdownFailureModule_ =
                        modules_[started].get();
                }
            }
        }

        lastShutdownClean_ = rollbackClean;
        throw;
    }
}

bool ModuleRegistry::shutdownAll() noexcept {
    lastShutdownFailureModule_ = nullptr;

    bool clean = true;
    for (auto it = modules_.rbegin(); it != modules_.rend(); ++it) {
        (*it)->shutdown();
        if (!(*it)->shutdownSucceeded()) {
            clean = false;
            if (lastShutdownFailureModule_ == nullptr) {
                lastShutdownFailureModule_ = (*it).get();
            }
        }
    }

    lastShutdownClean_ = clean;
    return clean;
}

void ModuleRegistry::watchdogAll(double fixedDeltaSeconds) {
    lastWatchdogFailureModule_ = nullptr;

    for (const auto& module : modules_) {
        try {
            module->watchdog(fixedDeltaSeconds);
        } catch (...) {
            lastWatchdogFailureModule_ = module.get();
            throw;
        }
    }
}

bool ModuleRegistry::allHealthy() const noexcept {
    return firstUnhealthyModuleName().empty();
}

bool ModuleRegistry::lastShutdownClean() const noexcept {
    return lastShutdownClean_;
}

std::string_view
ModuleRegistry::lastStartupFailureModuleName() const noexcept {
    return lastStartupFailureModule_ != nullptr
        ? lastStartupFailureModule_->name()
        : std::string_view{};
}

std::string_view
ModuleRegistry::lastShutdownFailureModuleName() const noexcept {
    return lastShutdownFailureModule_ != nullptr
        ? lastShutdownFailureModule_->name()
        : std::string_view{};
}

std::string_view
ModuleRegistry::lastWatchdogFailureModuleName() const noexcept {
    return lastWatchdogFailureModule_ != nullptr
        ? lastWatchdogFailureModule_->name()
        : std::string_view{};
}

std::string_view
ModuleRegistry::firstUnhealthyModuleName() const noexcept {
    for (const auto& module : modules_) {
        if (module->health() == ModuleHealth::Unhealthy) {
            return module->name();
        }
    }
    return {};
}

Module* ModuleRegistry::find(std::string_view name) noexcept {
    const auto it = index_.find(std::string{name});
    return it == index_.end() ? nullptr : it->second;
}

std::size_t ModuleRegistry::size() const noexcept {
    return modules_.size();
}

} // namespace trillion::core
