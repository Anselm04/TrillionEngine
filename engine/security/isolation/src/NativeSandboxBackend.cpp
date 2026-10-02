#include "trillion/security/NativeSandboxBackend.hpp"

namespace trillion::security {

std::unique_ptr<SandboxBackend> createWindowsSandboxBackend();
std::unique_ptr<SandboxBackend> createLinuxSandboxBackend();
std::unique_ptr<SandboxBackend> createMacOSSandboxBackend();

NativeSandboxPlatform nativeSandboxPlatform() noexcept {
#if defined(_WIN32)
    return NativeSandboxPlatform::Windows;
#elif defined(__APPLE__) && defined(__MACH__)
    return NativeSandboxPlatform::MacOS;
#elif defined(__linux__) && !defined(__ANDROID__)
    return NativeSandboxPlatform::Linux;
#else
    return NativeSandboxPlatform::Unsupported;
#endif
}

std::string nativeSandboxPlatformName() {
    switch (nativeSandboxPlatform()) {
        case NativeSandboxPlatform::Windows:
            return "windows";
        case NativeSandboxPlatform::Linux:
            return "linux";
        case NativeSandboxPlatform::MacOS:
            return "macos";
        case NativeSandboxPlatform::Unsupported:
            return "unsupported";
    }
    return "unsupported";
}

std::unique_ptr<SandboxBackend> createNativeSandboxBackend() {
#if defined(_WIN32)
    return createWindowsSandboxBackend();
#elif defined(__APPLE__) && defined(__MACH__)
    return createMacOSSandboxBackend();
#elif defined(__linux__) && !defined(__ANDROID__)
    return createLinuxSandboxBackend();
#else
    return {};
#endif
}

} // namespace trillion::security
