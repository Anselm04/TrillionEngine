#pragma once

#include "../DomainDescriptor.hpp"

namespace trillion::domains::telemetry_observability {

inline constexpr DomainDescriptor descriptor{
    74,
    "Telemetry / Observability",
    "telemetry_observability",
    DomainMaturity::Scaffolded
};

} // namespace trillion::domains::telemetry_observability
