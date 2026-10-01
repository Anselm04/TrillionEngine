#pragma once

#include "../DomainDescriptor.hpp"

namespace trillion::domains::physics {

inline constexpr DomainDescriptor descriptor{
    22,
    "Physics",
    "physics",
    DomainMaturity::Scaffolded
};

} // namespace trillion::domains::physics
