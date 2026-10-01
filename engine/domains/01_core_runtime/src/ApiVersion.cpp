#include "trillion/core/foundation/ApiVersion.hpp"

#include <string>

namespace trillion::core::foundation {

std::string ApiVersion::toString() const {
    return std::to_string(major) + "." +
           std::to_string(minor) + "." +
           std::to_string(patch);
}

} // namespace trillion::core::foundation
