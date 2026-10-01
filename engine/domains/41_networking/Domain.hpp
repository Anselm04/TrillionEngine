#pragma once

#include "../DomainDescriptor.hpp"

namespace trillion::domains::networking {

inline constexpr DomainDescriptor descriptor{
    41,
    "Networking",
    "networking",
    DomainMaturity::Scaffolded
};

} // namespace trillion::domains::networking
