#pragma once

#include "../DomainDescriptor.hpp"

namespace trillion::domains::core_runtime {

inline constexpr DomainDescriptor descriptor{
    1,
    "Core Runtime / Engine Kernel",
    "core_runtime",
    DomainMaturity::Scaffolded
};

} // namespace trillion::domains::core_runtime
