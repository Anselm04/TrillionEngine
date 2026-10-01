#pragma once

#include "../DomainDescriptor.hpp"

namespace trillion::domains::online_services {

inline constexpr DomainDescriptor descriptor{
    45,
    "Online Services",
    "online_services",
    DomainMaturity::Scaffolded
};

} // namespace trillion::domains::online_services
