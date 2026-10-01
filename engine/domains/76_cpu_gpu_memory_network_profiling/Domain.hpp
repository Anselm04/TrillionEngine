#pragma once

#include "../DomainDescriptor.hpp"

namespace trillion::domains::cpu_gpu_memory_network_profiling {

inline constexpr DomainDescriptor descriptor{
    76,
    "CPU / GPU / Memory / Network Profiling",
    "cpu_gpu_memory_network_profiling",
    DomainMaturity::Scaffolded
};

} // namespace trillion::domains::cpu_gpu_memory_network_profiling
