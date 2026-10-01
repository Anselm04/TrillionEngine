#pragma once

#include "../DomainDescriptor.hpp"

namespace trillion::domains::audio {

inline constexpr DomainDescriptor descriptor{
    30,
    "Audio",
    "audio",
    DomainMaturity::Scaffolded
};

} // namespace trillion::domains::audio
