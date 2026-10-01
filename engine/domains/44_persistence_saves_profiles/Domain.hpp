#pragma once

#include "../DomainDescriptor.hpp"

namespace trillion::domains::persistence_saves_profiles {

inline constexpr DomainDescriptor descriptor{
    44,
    "Persistence / Saves / Profiles",
    "persistence_saves_profiles",
    DomainMaturity::Scaffolded
};

} // namespace trillion::domains::persistence_saves_profiles
