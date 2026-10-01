#pragma once

#include "../DomainDescriptor.hpp"

namespace trillion::domains::material_system {

inline constexpr DomainDescriptor descriptor{
    12,
    "Material System",
    "material_system",
    DomainMaturity::Scaffolded
};

} // namespace trillion::domains::material_system
