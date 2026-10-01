#pragma once

#include "../DomainDescriptor.hpp"

namespace trillion::domains::world_ecs_scene {

inline constexpr DomainDescriptor descriptor{
    18,
    "World / ECS / Scene System",
    "world_ecs_scene",
    DomainMaturity::Scaffolded
};

} // namespace trillion::domains::world_ecs_scene
