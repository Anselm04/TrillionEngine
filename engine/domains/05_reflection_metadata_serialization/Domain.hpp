#pragma once

#include "../DomainDescriptor.hpp"

namespace trillion::domains::reflection_metadata_serialization {

inline constexpr DomainDescriptor descriptor{
    5,
    "Reflection / Metadata / Serialization",
    "reflection_metadata_serialization",
    DomainMaturity::Scaffolded
};

} // namespace trillion::domains::reflection_metadata_serialization
