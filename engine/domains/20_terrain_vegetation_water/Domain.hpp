#pragma once

#include "../DomainDescriptor.hpp"

namespace trillion::domains::terrain_vegetation_water {

inline constexpr DomainDescriptor descriptor{
    20,
    "Terrain / Vegetation / Water",
    "terrain_vegetation_water",
    DomainMaturity::Scaffolded
};

} // namespace trillion::domains::terrain_vegetation_water
