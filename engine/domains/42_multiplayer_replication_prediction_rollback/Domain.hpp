#pragma once

#include "../DomainDescriptor.hpp"

namespace trillion::domains::multiplayer_replication_prediction_rollback {

inline constexpr DomainDescriptor descriptor{
    42,
    "Multiplayer Replication / Prediction / Rollback",
    "multiplayer_replication_prediction_rollback",
    DomainMaturity::Scaffolded
};

} // namespace trillion::domains::multiplayer_replication_prediction_rollback
