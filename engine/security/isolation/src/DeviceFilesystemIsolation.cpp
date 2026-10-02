#include "trillion/security/DeviceFilesystemIsolation.hpp"

#if defined(__APPLE__)
#include <TargetConditionals.h>
#endif

namespace trillion::security {

DeviceFilesystemIsolationModel
currentDeviceFilesystemIsolationModel() noexcept {
#if defined(__EMSCRIPTEN__)
    return {
        DeviceFilesystemPlatform::Web,
        DeviceFilesystemBoundary::BrowserSandboxAndBroker,
        IsolationEvidence::ToolchainCompiled,
        true,
        true
    };
#elif defined(__ANDROID__)
    return {
        DeviceFilesystemPlatform::Android,
        DeviceFilesystemBoundary::PlatformAppSandboxAndBroker,
        IsolationEvidence::ToolchainCompiled,
        true,
        true
    };
#elif defined(_WIN32)
    return {
        DeviceFilesystemPlatform::Windows,
        DeviceFilesystemBoundary::NativeProcessSandboxAndBroker,
        IsolationEvidence::RuntimeVerified,
        true,
        true
    };
#elif defined(__APPLE__)
    #if (defined(TARGET_OS_IPHONE) && TARGET_OS_IPHONE) ||         (defined(TARGET_OS_TV) && TARGET_OS_TV) ||         (defined(TARGET_OS_VISION) && TARGET_OS_VISION)
    return {
        DeviceFilesystemPlatform::AppleMobile,
        DeviceFilesystemBoundary::PlatformAppSandboxAndBroker,
        IsolationEvidence::ToolchainCompiled,
        true,
        true
    };
    #else
    return {
        DeviceFilesystemPlatform::MacOS,
        DeviceFilesystemBoundary::NativeProcessSandboxAndBroker,
        IsolationEvidence::RuntimeVerified,
        true,
        true
    };
    #endif
#elif defined(__FreeBSD__)
    return {
        DeviceFilesystemPlatform::FreeBSD,
        DeviceFilesystemBoundary::BrokerPlusHostIsolationRequired,
        IsolationEvidence::ToolchainCompiled,
        true,
        true
    };
#elif defined(__linux__)
    return {
        DeviceFilesystemPlatform::Linux,
        DeviceFilesystemBoundary::NativeProcessSandboxAndBroker,
        IsolationEvidence::RuntimeVerified,
        true,
        true
    };
#else
    return {
        DeviceFilesystemPlatform::Custom,
        DeviceFilesystemBoundary::BrokerPlusHostIsolationRequired,
        IsolationEvidence::ArchitectureOnly,
        true,
        true
    };
#endif
}

std::string_view toString(
    DeviceFilesystemPlatform platform) noexcept {
    switch (platform) {
        case DeviceFilesystemPlatform::Windows: return "windows";
        case DeviceFilesystemPlatform::Linux: return "linux";
        case DeviceFilesystemPlatform::MacOS: return "macos";
        case DeviceFilesystemPlatform::Android: return "android";
        case DeviceFilesystemPlatform::AppleMobile: return "apple-mobile";
        case DeviceFilesystemPlatform::Web: return "web";
        case DeviceFilesystemPlatform::ChromeOS: return "chromeos";
        case DeviceFilesystemPlatform::FreeBSD: return "freebsd";
        case DeviceFilesystemPlatform::Console: return "console";
        case DeviceFilesystemPlatform::Cloud: return "cloud";
        case DeviceFilesystemPlatform::Embedded: return "embedded";
        case DeviceFilesystemPlatform::Custom: return "custom";
    }
    return "custom";
}

std::string_view toString(
    DeviceFilesystemBoundary boundary) noexcept {
    switch (boundary) {
        case DeviceFilesystemBoundary::NativeProcessSandboxAndBroker:
            return "native-process-sandbox-plus-broker";
        case DeviceFilesystemBoundary::PlatformAppSandboxAndBroker:
            return "platform-app-sandbox-plus-broker";
        case DeviceFilesystemBoundary::BrowserSandboxAndBroker:
            return "browser-sandbox-plus-broker";
        case DeviceFilesystemBoundary::PlatformHolderSandboxAndBroker:
            return "platform-holder-sandbox-plus-broker";
        case DeviceFilesystemBoundary::BrokerPlusHostIsolationRequired:
            return "broker-plus-host-isolation-required";
    }
    return "broker-plus-host-isolation-required";
}

std::string_view toString(IsolationEvidence evidence) noexcept {
    switch (evidence) {
        case IsolationEvidence::ArchitectureOnly:
            return "architecture-only";
        case IsolationEvidence::ToolchainCompiled:
            return "toolchain-compiled";
        case IsolationEvidence::RuntimeVerified:
            return "runtime-verified";
    }
    return "architecture-only";
}

} // namespace trillion::security
