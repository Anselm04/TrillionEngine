#pragma once

#include "../DomainDescriptor.hpp"

namespace trillion::domains::launcher_updater {

inline constexpr DomainDescriptor descriptor{
    70,
    "Launcher / Updater",
    "launcher_updater",
    DomainMaturity::Scaffolded
};

} // namespace trillion::domains::launcher_updater
