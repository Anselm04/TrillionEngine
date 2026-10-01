#include "trillion/core/foundation/NativeTarget.hpp"

#if defined(__APPLE__)
#include <TargetConditionals.h>
#endif

namespace trillion::core::foundation {
namespace {

[[nodiscard]] constexpr OperatingSystem detectOperatingSystem() noexcept {
#if defined(__EMSCRIPTEN__)
    return OperatingSystem::Web;
#elif defined(__ANDROID__)
    return OperatingSystem::Android;
#elif defined(_WIN32)
    return OperatingSystem::Windows;
#elif defined(__APPLE__)
    #if defined(TARGET_OS_VISION) && TARGET_OS_VISION
        return OperatingSystem::VisionOS;
    #elif defined(TARGET_OS_TV) && TARGET_OS_TV
        return OperatingSystem::TvOS;
    #elif TARGET_OS_IPHONE
        // iPadOS uses the iOS SDK toolchain. Runtime device classification
        // determines phone vs tablet later in the Platform domain.
        return OperatingSystem::IOS;
    #else
        return OperatingSystem::MacOS;
    #endif
#elif defined(__FreeBSD__)
    return OperatingSystem::FreeBSD;
#elif defined(__linux__)
    return OperatingSystem::Linux;
#else
    return OperatingSystem::Custom;
#endif
}

[[nodiscard]] constexpr CpuArchitecture detectArchitecture() noexcept {
#if defined(__wasm64__)
    return CpuArchitecture::Wasm64;
#elif defined(__wasm32__) || defined(__EMSCRIPTEN__)
    return CpuArchitecture::Wasm32;
#elif defined(__aarch64__) || defined(_M_ARM64)
    return CpuArchitecture::Arm64;
#elif defined(__arm__) || defined(_M_ARM)
    return CpuArchitecture::Arm32;
#elif defined(__x86_64__) || defined(_M_X64)
    return CpuArchitecture::X86_64;
#elif defined(__i386__) || defined(_M_IX86)
    return CpuArchitecture::X86;
#elif defined(__riscv) && (__riscv_xlen == 64)
    return CpuArchitecture::RiscV64;
#else
    return CpuArchitecture::Custom;
#endif
}

[[nodiscard]] constexpr AddressWidth detectAddressWidth() noexcept {
    if constexpr (sizeof(void*) == 4) {
        return AddressWidth::Bits32;
    } else if constexpr (sizeof(void*) == 8) {
        return AddressWidth::Bits64;
    } else if constexpr (sizeof(void*) == 16) {
        return AddressWidth::Bits128;
    } else {
        return AddressWidth::Custom;
    }
}

[[nodiscard]] constexpr ExecutionEnvironment detectEnvironment() noexcept {
#if defined(__EMSCRIPTEN__)
    return ExecutionEnvironment::Browser;
#elif defined(__APPLE__) && defined(TARGET_OS_SIMULATOR) && TARGET_OS_SIMULATOR
    return ExecutionEnvironment::Simulator;
#else
    return ExecutionEnvironment::Native;
#endif
}

} // namespace

PlatformTarget detectNativeBuildTarget() {
    PlatformTarget target{
        .operatingSystem = detectOperatingSystem(),
        .architecture = detectArchitecture(),
        .deviceClass = DeviceClass::Unknown,
        .environment = detectEnvironment(),
        .endianness = nativeEndianness(),
        .addressWidth = detectAddressWidth(),
        .platformId = {},
        .architectureId = {}
    };

    if (target.operatingSystem == OperatingSystem::Custom) {
        target.platformId = "unrecognized-native-platform";
    }

    if (target.architecture == CpuArchitecture::Custom) {
        target.architectureId = "unrecognized-native-architecture";
    }

    return target;
}

} // namespace trillion::core::foundation
