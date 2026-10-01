#pragma once

#include "../DomainDescriptor.hpp"

namespace trillion::domains::runtime_ui {

inline constexpr DomainDescriptor descriptor{
    32,
    "Runtime UI",
    "runtime_ui",
    DomainMaturity::Scaffolded
};

} // namespace trillion::domains::runtime_ui
