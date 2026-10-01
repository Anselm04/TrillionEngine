#pragma once

#include "../DomainDescriptor.hpp"

namespace trillion::domains::post_processing_hdr_image_quality {

inline constexpr DomainDescriptor descriptor{
    14,
    "Post-Processing / HDR / Image Quality",
    "post_processing_hdr_image_quality",
    DomainMaturity::Scaffolded
};

} // namespace trillion::domains::post_processing_hdr_image_quality
