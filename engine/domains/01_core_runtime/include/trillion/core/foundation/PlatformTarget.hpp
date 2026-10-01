#pragma once

#include "Result.hpp"

#include <bit>
#include <cstdint>
#include <string>
#include <string_view>

namespace trillion::core::foundation {

enum class OperatingSystem : std::uint8_t {
    Unknown,
    Windows,
    Linux,
    MacOS,
    IOS,
    IPadOS,
    Android,
    ChromeOS,
    Web,
    TvOS,
    VisionOS,
    FreeBSD,
    Console,
    PlayStation,
    Xbox,
    Nintendo,
    Custom
};

enum class CpuArchitecture : std::uint8_t {
    Unknown,
    X86,
    X86_64,
    Arm32,
    Arm64,
    Wasm32,
    Wasm64,
    RiscV64,
    Custom
};

enum class DeviceClass : std::uint8_t {
    Unknown,
    Desktop,
    Laptop,
    Phone,
    Tablet,
    GamingHandheld,
    Console,
    XR,
    Server,
    CloudInstance,
    Browser,
    Embedded,
    Custom
};

enum class ExecutionEnvironment : std::uint8_t {
    Native,
    Browser,
    Container,
    VirtualMachine,
    Simulator,
    Emulator,
    Headless,
    Cloud,
    Custom
};

enum class Endianness : std::uint8_t {
    Unknown,
    Little,
    Big,
    Mixed
};

enum class AddressWidth : std::uint16_t {
    Unknown = 0,
    Bits32 = 32,
    Bits64 = 64,
    Bits128 = 128,
    Custom = 65535
};

struct PlatformTarget final {
    OperatingSystem operatingSystem{OperatingSystem::Unknown};
    CpuArchitecture architecture{CpuArchitecture::Unknown};
    DeviceClass deviceClass{DeviceClass::Unknown};
    ExecutionEnvironment environment{ExecutionEnvironment::Native};
    Endianness endianness{Endianness::Unknown};
    AddressWidth addressWidth{AddressWidth::Unknown};

    // Stable identifiers allow future platforms/architectures to plug in without
    // changing the public enum immediately.
    std::string platformId{};
    std::string architectureId{};

    [[nodiscard]] bool isCustomPlatform() const noexcept {
        return operatingSystem == OperatingSystem::Custom;
    }

    [[nodiscard]] bool isCustomArchitecture() const noexcept {
        return architecture == CpuArchitecture::Custom;
    }

    [[nodiscard]] Result<void> validate() const;
};

[[nodiscard]] std::string_view toString(OperatingSystem value) noexcept;
[[nodiscard]] std::string_view toString(CpuArchitecture value) noexcept;
[[nodiscard]] std::string_view toString(DeviceClass value) noexcept;
[[nodiscard]] std::string_view toString(ExecutionEnvironment value) noexcept;
[[nodiscard]] std::string_view toString(Endianness value) noexcept;

[[nodiscard]] constexpr Endianness nativeEndianness() noexcept {
    if constexpr (std::endian::native == std::endian::little) {
        return Endianness::Little;
    } else if constexpr (std::endian::native == std::endian::big) {
        return Endianness::Big;
    } else {
        return Endianness::Mixed;
    }
}

} // namespace trillion::core::foundation
