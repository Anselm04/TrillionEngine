#pragma once

#include "../DomainDescriptor.hpp"

namespace trillion::domains::asset_content_pipeline {

inline constexpr DomainDescriptor descriptor{
    16,
    "Asset / Content Pipeline",
    "asset_content_pipeline",
    DomainMaturity::Scaffolded
};

} // namespace trillion::domains::asset_content_pipeline
