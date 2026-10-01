#pragma once

#include "../DomainDescriptor.hpp"

namespace trillion::domains::memory_management {

inline constexpr DomainDescriptor descriptor{
    2,
    "Memory Management",
    "memory_management",
    DomainMaturity::Scaffolded
};

} // namespace trillion::domains::memory_management
