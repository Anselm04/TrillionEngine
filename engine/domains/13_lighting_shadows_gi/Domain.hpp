#pragma once

#include "../DomainDescriptor.hpp"

namespace trillion::domains::lighting_shadows_gi {

inline constexpr DomainDescriptor descriptor{
    13,
    "Lighting / Shadows / GI",
    "lighting_shadows_gi",
    DomainMaturity::Scaffolded
};

} // namespace trillion::domains::lighting_shadows_gi
