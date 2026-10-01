#pragma once

#include "../DomainDescriptor.hpp"

namespace trillion::domains::platform_abstraction {

inline constexpr DomainDescriptor descriptor{
    6,
    "Platform Abstraction",
    "platform_abstraction",
    DomainMaturity::Scaffolded
};

} // namespace trillion::domains::platform_abstraction
