#pragma once

#include "../DomainDescriptor.hpp"

namespace trillion::domains::benchmark_laboratory {

inline constexpr DomainDescriptor descriptor{
    80,
    "Benchmark Laboratory",
    "benchmark_laboratory",
    DomainMaturity::Scaffolded
};

} // namespace trillion::domains::benchmark_laboratory
