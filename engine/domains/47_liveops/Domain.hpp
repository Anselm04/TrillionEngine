#pragma once

#include "../DomainDescriptor.hpp"

namespace trillion::domains::liveops {

inline constexpr DomainDescriptor descriptor{
    47,
    "LiveOps",
    "liveops",
    DomainMaturity::Scaffolded
};

} // namespace trillion::domains::liveops
