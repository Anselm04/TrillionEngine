#pragma once

#include <string_view>

namespace trillion::core {

inline constexpr int kVersionMajor = 0;
inline constexpr int kVersionMinor = 2;
inline constexpr int kVersionPatch = 0;
inline constexpr std::string_view kVersion = "0.2.0-dev";
inline constexpr std::string_view kEngineName = "TrillionEngine";

} // namespace trillion::core
