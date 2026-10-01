#include "trillion/core/foundation/ConsolePlatformAdapter.hpp"

namespace trillion::core::foundation {

Result<void> ConsoleAdapterDescriptor::validate() const {
    if (stableId.empty()) {
        return Result<void>::failure(Error::make(
            ErrorCode::InvalidArgument,
            "Console adapter requires a stableId."));
    }

    if (adapterApiVersion.major == 0U) {
        return Result<void>::failure(Error::make(
            ErrorCode::InvalidArgument,
            "Console adapter API major version must be non-zero."));
    }

    return Result<void>::success();
}

std::string_view toString(const ConsoleFamily family) noexcept {
    switch (family) {
    case ConsoleFamily::Xbox: return "xbox";
    case ConsoleFamily::PlayStation: return "playstation";
    case ConsoleFamily::Nintendo: return "nintendo";
    }

    return "unknown";
}

std::string_view toString(
    const ConsoleCertificationState state) noexcept {
    switch (state) {
    case ConsoleCertificationState::ArchitectureReady:
        return "architecture_ready";
    case ConsoleCertificationState::SdkRequired:
        return "sdk_required";
    case ConsoleCertificationState::ToolchainVerified:
        return "toolchain_verified";
    case ConsoleCertificationState::HardwareVerified:
        return "hardware_verified";
    case ConsoleCertificationState::PlatformCertified:
        return "platform_certified";
    }

    return "unknown";
}

ConsoleAdapterDescriptor makeXboxAdapterDescriptor() {
    return ConsoleAdapterDescriptor{
        .family = ConsoleFamily::Xbox,
        .stableId = "trillion.console.xbox",
        .adapterApiVersion = ApiVersion{1, 0, 0},
        .certification = ConsoleCertificationState::SdkRequired
    };
}

ConsoleAdapterDescriptor makePlayStationAdapterDescriptor() {
    return ConsoleAdapterDescriptor{
        .family = ConsoleFamily::PlayStation,
        .stableId = "trillion.console.playstation",
        .adapterApiVersion = ApiVersion{1, 0, 0},
        .certification = ConsoleCertificationState::SdkRequired
    };
}

ConsoleAdapterDescriptor makeNintendoAdapterDescriptor() {
    return ConsoleAdapterDescriptor{
        .family = ConsoleFamily::Nintendo,
        .stableId = "trillion.console.nintendo",
        .adapterApiVersion = ApiVersion{1, 0, 0},
        .certification = ConsoleCertificationState::SdkRequired
    };
}

} // namespace trillion::core::foundation
