#pragma once

#include <string_view>

namespace trillion::security {

enum class DeviceFilesystemPlatform {
    Windows,
    Linux,
    MacOS,
    Android,
    AppleMobile,
    Web,
    ChromeOS,
    FreeBSD,
    Console,
    Cloud,
    Embedded,
    Custom
};

enum class DeviceFilesystemBoundary {
    NativeProcessSandboxAndBroker,
    PlatformAppSandboxAndBroker,
    BrowserSandboxAndBroker,
    PlatformHolderSandboxAndBroker,
    BrokerPlusHostIsolationRequired
};

enum class IsolationEvidence {
    ArchitectureOnly,
    ToolchainCompiled,
    RuntimeVerified
};

struct DeviceFilesystemIsolationModel {
    DeviceFilesystemPlatform platform{DeviceFilesystemPlatform::Custom};
    DeviceFilesystemBoundary boundary{
        DeviceFilesystemBoundary::BrokerPlusHostIsolationRequired};
    IsolationEvidence evidence{IsolationEvidence::ArchitectureOnly};
    bool denyByDefaultRequired{true};
    bool brokerRequired{true};
};

[[nodiscard]] DeviceFilesystemIsolationModel
currentDeviceFilesystemIsolationModel() noexcept;

[[nodiscard]] std::string_view toString(
    DeviceFilesystemPlatform platform) noexcept;

[[nodiscard]] std::string_view toString(
    DeviceFilesystemBoundary boundary) noexcept;

[[nodiscard]] std::string_view toString(
    IsolationEvidence evidence) noexcept;

} // namespace trillion::security
