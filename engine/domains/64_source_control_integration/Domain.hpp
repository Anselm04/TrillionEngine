#pragma once

#include "../DomainDescriptor.hpp"

namespace trillion::domains::source_control_integration {

inline constexpr DomainDescriptor descriptor{
    64,
    "Source Control Integration",
    "source_control_integration",
    DomainMaturity::Scaffolded
};

} // namespace trillion::domains::source_control_integration
