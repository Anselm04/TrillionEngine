#pragma once

#include "../DomainDescriptor.hpp"

namespace trillion::domains::camera_systems {

inline constexpr DomainDescriptor descriptor{
    28,
    "Camera Systems",
    "camera_systems",
    DomainMaturity::Scaffolded
};

} // namespace trillion::domains::camera_systems
