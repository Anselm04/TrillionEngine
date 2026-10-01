#pragma once

#include "../DomainDescriptor.hpp"

namespace trillion::domains::photogrammetry_lidar_scan_pipeline {

inline constexpr DomainDescriptor descriptor{
    58,
    "Photogrammetry / LiDAR / Scan Pipeline",
    "photogrammetry_lidar_scan_pipeline",
    DomainMaturity::Scaffolded
};

} // namespace trillion::domains::photogrammetry_lidar_scan_pipeline
