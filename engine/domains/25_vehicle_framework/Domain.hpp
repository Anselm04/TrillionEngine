#pragma once

#include "../DomainDescriptor.hpp"

namespace trillion::domains::vehicle_framework {

inline constexpr DomainDescriptor descriptor{
    25,
    "Vehicle Framework",
    "vehicle_framework",
    DomainMaturity::Scaffolded
};

} // namespace trillion::domains::vehicle_framework
