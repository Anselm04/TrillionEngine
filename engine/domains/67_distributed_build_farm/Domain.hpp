#pragma once

#include "../DomainDescriptor.hpp"

namespace trillion::domains::distributed_build_farm {

inline constexpr DomainDescriptor descriptor{
    67,
    "Distributed Build Farm",
    "distributed_build_farm",
    DomainMaturity::Scaffolded
};

} // namespace trillion::domains::distributed_build_farm
