#pragma once

#include "DomainDescriptor.hpp"

#include <span>

namespace trillion::domains {

[[nodiscard]] std::span<const DomainDescriptor> allDomains() noexcept;
[[nodiscard]] const DomainDescriptor* findDomain(std::uint16_t id) noexcept;
[[nodiscard]] const DomainDescriptor* findDomain(std::string_view slug) noexcept;

} // namespace trillion::domains
