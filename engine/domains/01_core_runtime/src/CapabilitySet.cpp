#include "trillion/core/foundation/CapabilitySet.hpp"

#include <utility>

namespace trillion::core::foundation {

Result<void> CapabilitySet::registerCapability(
    std::string name,
    const ApiVersion version) {
    if (name.empty()) {
        return Result<void>::failure(Error::make(
            ErrorCode::InvalidArgument,
            "Capability name must not be empty."));
    }

    const auto [iterator, inserted] =
        capabilities_.emplace(std::move(name), version);

    if (!inserted) {
        return Result<void>::failure(Error::make(
            ErrorCode::AlreadyExists,
            "Capability is already registered: " + iterator->first));
    }

    return Result<void>::success();
}

bool CapabilitySet::contains(const std::string_view name) const noexcept {
    return capabilities_.find(name) != capabilities_.end();
}

bool CapabilitySet::supports(
    const std::string_view name,
    const ApiVersion required) const noexcept {
    const auto iterator = capabilities_.find(name);
    return iterator != capabilities_.end() &&
           iterator->second.supports(required);
}

std::optional<ApiVersion> CapabilitySet::versionOf(
    const std::string_view name) const noexcept {
    const auto iterator = capabilities_.find(name);
    if (iterator == capabilities_.end()) {
        return std::nullopt;
    }

    return iterator->second;
}

} // namespace trillion::core::foundation
