#pragma once

#include "trillion/security/SandboxBackend.hpp"

#include <memory>
#include <string>

namespace trillion::security {

enum class NativeSandboxPlatform {
    Windows,
    Linux,
    MacOS,
    Unsupported
};

[[nodiscard]] NativeSandboxPlatform nativeSandboxPlatform() noexcept;
[[nodiscard]] std::string nativeSandboxPlatformName();
[[nodiscard]] std::unique_ptr<SandboxBackend> createNativeSandboxBackend();

} // namespace trillion::security
