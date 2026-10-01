#pragma once

#include "../DomainDescriptor.hpp"

namespace trillion::domains::replay_spectator_broadcast {

inline constexpr DomainDescriptor descriptor{
    43,
    "Replay / Spectator / Broadcast",
    "replay_spectator_broadcast",
    DomainMaturity::Scaffolded
};

} // namespace trillion::domains::replay_spectator_broadcast
