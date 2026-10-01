#pragma once

#include "ApiVersion.hpp"
#include "Result.hpp"

#include <map>
#include <optional>
#include <string>
#include <string_view>

namespace trillion::core::foundation {

class CapabilitySet final {
public:
    [[nodiscard]] Result<void> registerCapability(
        std::string name,
        ApiVersion version);

    [[nodiscard]] bool contains(std::string_view name) const noexcept;

    [[nodiscard]] bool supports(
        std::string_view name,
        ApiVersion required) const noexcept;

    [[nodiscard]] std::optional<ApiVersion> versionOf(
        std::string_view name) const noexcept;

    [[nodiscard]] std::size_t size() const noexcept {
        return capabilities_.size();
    }

private:
    std::map<std::string, ApiVersion, std::less<>> capabilities_;
};

} // namespace trillion::core::foundation
