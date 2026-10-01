#pragma once

#include "../DomainDescriptor.hpp"

namespace trillion::domains::crash_reporting_diagnostics {

inline constexpr DomainDescriptor descriptor{
    75,
    "Crash Reporting / Diagnostics",
    "crash_reporting_diagnostics",
    DomainMaturity::Scaffolded
};

} // namespace trillion::domains::crash_reporting_diagnostics
