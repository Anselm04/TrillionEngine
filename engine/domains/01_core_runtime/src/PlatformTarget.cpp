#include "trillion/core/foundation/PlatformTarget.hpp"

namespace trillion::core::foundation {

std::string_view toString(const OperatingSystem value) noexcept {
    switch (value) {
    case OperatingSystem::Unknown: return "unknown";
    case OperatingSystem::Windows: return "windows";
    case OperatingSystem::Linux: return "linux";
    case OperatingSystem::MacOS: return "macos";
    case OperatingSystem::IOS: return "ios";
    case OperatingSystem::IPadOS: return "ipados";
    case OperatingSystem::Android: return "android";
    case OperatingSystem::ChromeOS: return "chromeos";
    case OperatingSystem::Web: return "web";
    case OperatingSystem::TvOS: return "tvos";
    case OperatingSystem::VisionOS: return "visionos";
    case OperatingSystem::FreeBSD: return "freebsd";
    case OperatingSystem::Console: return "console";
    case OperatingSystem::PlayStation: return "playstation";
    case OperatingSystem::Xbox: return "xbox";
    case OperatingSystem::Nintendo: return "nintendo";
    case OperatingSystem::Custom: return "custom";
    }
    return "unknown";
}

std::string_view toString(const CpuArchitecture value) noexcept {
    switch (value) {
    case CpuArchitecture::Unknown: return "unknown";
    case CpuArchitecture::X86: return "x86";
    case CpuArchitecture::X86_64: return "x86_64";
    case CpuArchitecture::Arm32: return "arm32";
    case CpuArchitecture::Arm64: return "arm64";
    case CpuArchitecture::Wasm32: return "wasm32";
    case CpuArchitecture::Wasm64: return "wasm64";
    case CpuArchitecture::RiscV64: return "riscv64";
    case CpuArchitecture::Custom: return "custom";
    }
    return "unknown";
}

std::string_view toString(const DeviceClass value) noexcept {
    switch (value) {
    case DeviceClass::Unknown: return "unknown";
    case DeviceClass::Desktop: return "desktop";
    case DeviceClass::Laptop: return "laptop";
    case DeviceClass::Phone: return "phone";
    case DeviceClass::Tablet: return "tablet";
    case DeviceClass::GamingHandheld: return "gaming_handheld";
    case DeviceClass::Console: return "console";
    case DeviceClass::XR: return "xr";
    case DeviceClass::Server: return "server";
    case DeviceClass::CloudInstance: return "cloud_instance";
    case DeviceClass::Browser: return "browser";
    case DeviceClass::Embedded: return "embedded";
    case DeviceClass::Custom: return "custom";
    }
    return "unknown";
}

std::string_view toString(const ExecutionEnvironment value) noexcept {
    switch (value) {
    case ExecutionEnvironment::Native: return "native";
    case ExecutionEnvironment::Browser: return "browser";
    case ExecutionEnvironment::Container: return "container";
    case ExecutionEnvironment::VirtualMachine: return "virtual_machine";
    case ExecutionEnvironment::Simulator: return "simulator";
    case ExecutionEnvironment::Emulator: return "emulator";
    case ExecutionEnvironment::Headless: return "headless";
    case ExecutionEnvironment::Cloud: return "cloud";
    case ExecutionEnvironment::Custom: return "custom";
    }
    return "custom";
}

std::string_view toString(const Endianness value) noexcept {
    switch (value) {
    case Endianness::Unknown: return "unknown";
    case Endianness::Little: return "little";
    case Endianness::Big: return "big";
    case Endianness::Mixed: return "mixed";
    }
    return "unknown";
}

Result<void> PlatformTarget::validate() const {
    if (operatingSystem == OperatingSystem::Unknown) {
        return Result<void>::failure(Error::make(
            ErrorCode::InvalidArgument,
            "Platform target must identify an operating system or custom platform."));
    }

    if (architecture == CpuArchitecture::Unknown) {
        return Result<void>::failure(Error::make(
            ErrorCode::InvalidArgument,
            "Platform target must identify a CPU architecture or custom architecture."));
    }

    if (endianness == Endianness::Unknown) {
        return Result<void>::failure(Error::make(
            ErrorCode::InvalidArgument,
            "Platform target endianness must be known."));
    }

    if (addressWidth == AddressWidth::Unknown) {
        return Result<void>::failure(Error::make(
            ErrorCode::InvalidArgument,
            "Platform target address width must be known."));
    }

    if (isCustomPlatform() && platformId.empty()) {
        return Result<void>::failure(Error::make(
            ErrorCode::InvalidArgument,
            "Custom platform targets require a stable platformId."));
    }

    if (isCustomArchitecture() && architectureId.empty()) {
        return Result<void>::failure(Error::make(
            ErrorCode::InvalidArgument,
            "Custom CPU architectures require a stable architectureId."));
    }

    return Result<void>::success();
}

} // namespace trillion::core::foundation
