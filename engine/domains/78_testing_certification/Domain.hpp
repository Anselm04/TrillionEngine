#pragma once

#include "../DomainDescriptor.hpp"

namespace trillion::domains::testing_certification {

inline constexpr DomainDescriptor descriptor{
    78,
    "Testing / Certification",
    "testing_certification",
    DomainMaturity::Scaffolded
};

} // namespace trillion::domains::testing_certification
