#pragma once

#include "ApiVersion.hpp"
#include "CapabilitySet.hpp"
#include "PlatformTarget.hpp"
#include "Result.hpp"

#include <cstdint>
#include <string>
#include <string_view>

namespace trillion::core::foundation {

enum class ConsoleFamily : std::uint8_t {
    Xbox,
    PlayStation,
    Nintendo
};

enum class ConsoleCertificationState : std::uint8_t {
    ArchitectureReady,
    SdkRequired,
    ToolchainVerified,
    HardwareVerified,
    PlatformCertified
};

struct ConsoleSdkBinding final {
    ConsoleFamily family{ConsoleFamily::Xbox};
    std::string sdkName{};
    std::string sdkVersion{};
    std::string toolchainId{};
    std::string packagingBackendId{};
    std::string onlineServicesBackendId{};
    std::string inputBackendId{};
    std::string storageBackendId{};
    std::string graphicsBackendId{};
};

struct ConsoleAdapterDescriptor final {
    ConsoleFamily family{ConsoleFamily::Xbox};
    std::string stableId{};
    ApiVersion adapterApiVersion{1, 0, 0};
    ConsoleCertificationState certification{
        ConsoleCertificationState::ArchitectureReady
    };

    [[nodiscard]] Result<void> validate() const;
};

class IConsolePlatformAdapter {
public:
    virtual ~IConsolePlatformAdapter() = default;

    [[nodiscard]] virtual const ConsoleAdapterDescriptor& descriptor() const noexcept = 0;
    [[nodiscard]] virtual const PlatformTarget& target() const noexcept = 0;
    [[nodiscard]] virtual const CapabilitySet& capabilities() const noexcept = 0;

    // The SDK binding is intentionally opaque to Core. Vendor SDK-specific
    // objects live in the platform backend, never in public Core headers.
    [[nodiscard]] virtual Result<void> bindOfficialSdk(
        const ConsoleSdkBinding& binding) = 0;

    [[nodiscard]] virtual Result<void> initializePlatformServices() = 0;
    [[nodiscard]] virtual Result<void> suspendPlatformServices() = 0;
    [[nodiscard]] virtual Result<void> resumePlatformServices() = 0;
    [[nodiscard]] virtual Result<void> shutdownPlatformServices() = 0;
};

[[nodiscard]] std::string_view toString(ConsoleFamily family) noexcept;
[[nodiscard]] std::string_view toString(
    ConsoleCertificationState state) noexcept;

[[nodiscard]] ConsoleAdapterDescriptor makeXboxAdapterDescriptor();
[[nodiscard]] ConsoleAdapterDescriptor makePlayStationAdapterDescriptor();
[[nodiscard]] ConsoleAdapterDescriptor makeNintendoAdapterDescriptor();

} // namespace trillion::core::foundation
