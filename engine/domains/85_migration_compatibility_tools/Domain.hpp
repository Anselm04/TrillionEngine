#pragma once

#include "../DomainDescriptor.hpp"

namespace trillion::domains::migration_compatibility_tools {

inline constexpr DomainDescriptor descriptor{
    85,
    "Migration / Compatibility Tools",
    "migration_compatibility_tools",
    DomainMaturity::Scaffolded
};

} // namespace trillion::domains::migration_compatibility_tools
