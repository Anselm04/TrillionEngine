#pragma once

#include <cstdint>
#include <string_view>

namespace trillion::domains {

enum class DomainMaturity : std::uint8_t {
    Reserved,
    Scaffolded,
    Implemented,
    Verified,
    Production,
    Deprecated,
    Retired
};

struct DomainDescriptor {
    std::uint16_t id;
    std::string_view name;
    std::string_view slug;
    DomainMaturity maturity;
};

} // namespace trillion::domains
