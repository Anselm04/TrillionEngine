#pragma once

#include "../DomainDescriptor.hpp"

namespace trillion::domains::engine_version_manager {

inline constexpr DomainDescriptor descriptor{
    84,
    "Engine Version Manager",
    "engine_version_manager",
    DomainMaturity::Scaffolded
};

} // namespace trillion::domains::engine_version_manager
