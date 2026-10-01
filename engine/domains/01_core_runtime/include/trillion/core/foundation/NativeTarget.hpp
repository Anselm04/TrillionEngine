#pragma once

#include "PlatformTarget.hpp"

namespace trillion::core::foundation {

// Detects only facts the compiler can know reliably. Device form factor is
// intentionally left Unknown when it requires runtime platform APIs.
[[nodiscard]] PlatformTarget detectNativeBuildTarget();

} // namespace trillion::core::foundation
