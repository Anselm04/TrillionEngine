#pragma once

#include "../DomainDescriptor.hpp"

namespace trillion::domains::video_media {

inline constexpr DomainDescriptor descriptor{
    31,
    "Video / Media",
    "video_media",
    DomainMaturity::Scaffolded
};

} // namespace trillion::domains::video_media
