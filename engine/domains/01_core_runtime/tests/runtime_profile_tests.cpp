#include "trillion/core/foundation/RuntimeProfile.hpp"
#include "../../../../tests/TestSupport.hpp"

#include <cstdint>

namespace {

using namespace trillion::core::foundation;

PlatformTarget makeTarget(
    const OperatingSystem os,
    const CpuArchitecture cpu,
    const DeviceClass device,
    const ExecutionEnvironment environment,
    const AddressWidth width) {
    return PlatformTarget{
        .operatingSystem = os,
        .architecture = cpu,
        .deviceClass = device,
        .environment = environment,
        .endianness = Endianness::Little,
        .addressWidth = width
    };
}

void testMobileProfile() {
    RuntimeProfile profile{
        .target = makeTarget(
            OperatingSystem::Android,
            CpuArchitecture::Arm64,
            DeviceClass::Phone,
            ExecutionEnvironment::Native,
            AddressWidth::Bits64),
        .limits = RuntimeLimits{
            .logicalProcessorCount = 8U,
            .physicalMemoryBytes = 8ULL * 1024ULL * 1024ULL * 1024ULL,
            .memoryBudgetBytes = 2ULL * 1024ULL * 1024ULL * 1024ULL,
            .storageBudgetBytes = 8ULL * 1024ULL * 1024ULL * 1024ULL,
            .preferredWorkerCount = 4U
        },
        .traits = RuntimeTraits{
            .supportsThreads = true,
            .supportsDynamicLibraries = true,
            .supportsChildProcesses = false,
            .supportsPersistentFilesystem = true,
            .supportsNetworking = true,
            .supportsBackgroundExecution = false,
            .supportsSuspendResume = true,
            .batteryPowered = true,
            .thermallyConstrained = true,
            .memoryConstrained = true
        }
    };

    TRILLION_TEST_CHECK(profile.validate());
}

void testBrowserProfile() {
    RuntimeProfile profile{
        .target = makeTarget(
            OperatingSystem::Web,
            CpuArchitecture::Wasm32,
            DeviceClass::Browser,
            ExecutionEnvironment::Browser,
            AddressWidth::Bits32),
        .traits = RuntimeTraits{
            .supportsThreads = false,
            .supportsDynamicLibraries = false,
            .supportsChildProcesses = false,
            .supportsPersistentFilesystem = false,
            .supportsNetworking = true,
            .supportsBackgroundExecution = false,
            .supportsSuspendResume = true
        }
    };

    TRILLION_TEST_CHECK(profile.validate());

    profile.traits.supportsChildProcesses = true;
    TRILLION_TEST_CHECK(!profile.validate());
}

void testHeadlessServerProfile() {
    RuntimeProfile profile{
        .target = makeTarget(
            OperatingSystem::Linux,
            CpuArchitecture::X86_64,
            DeviceClass::Server,
            ExecutionEnvironment::Headless,
            AddressWidth::Bits64),
        .limits = RuntimeLimits{
            .logicalProcessorCount = 64U,
            .physicalMemoryBytes = 128ULL * 1024ULL * 1024ULL * 1024ULL,
            .memoryBudgetBytes = 96ULL * 1024ULL * 1024ULL * 1024ULL,
            .preferredWorkerCount = 56U
        },
        .traits = RuntimeTraits{
            .supportsThreads = true,
            .supportsDynamicLibraries = true,
            .supportsChildProcesses = true,
            .supportsPersistentFilesystem = true,
            .supportsNetworking = true,
            .supportsBackgroundExecution = true,
            .supportsSuspendResume = false,
            .batteryPowered = false,
            .thermallyConstrained = false,
            .memoryConstrained = false
        }
    };

    TRILLION_TEST_CHECK(profile.validate());
}

void testLimitsFailClosed() {
    RuntimeLimits invalid{
        .logicalProcessorCount = 0U
    };
    TRILLION_TEST_CHECK(!invalid.validate());

    RuntimeLimits impossibleMemory{
        .physicalMemoryBytes = 1024U,
        .memoryBudgetBytes = 2048U
    };
    TRILLION_TEST_CHECK(!impossibleMemory.validate());
}

void testCapabilityExtensions() {
    RuntimeProfile profile{
        .target = makeTarget(
            OperatingSystem::IPadOS,
            CpuArchitecture::Arm64,
            DeviceClass::Tablet,
            ExecutionEnvironment::Native,
            AddressWidth::Bits64)
    };

    const auto touch = profile.capabilities.registerCapability(
        "input.touch",
        ApiVersion{1, 0, 0});
    TRILLION_TEST_CHECK(touch);

    const auto haptics = profile.capabilities.registerCapability(
        "input.haptics",
        ApiVersion{1, 0, 0});
    TRILLION_TEST_CHECK(haptics);

    TRILLION_TEST_CHECK(profile.capabilities.supports("input.touch", ApiVersion{1, 0, 0}));
    TRILLION_TEST_CHECK(profile.validate());
}

void testAdditionalDeviceClasses() {
    const PlatformTarget ipad{
        .operatingSystem = OperatingSystem::IPadOS,
        .architecture = CpuArchitecture::Arm64,
        .deviceClass = DeviceClass::Tablet,
        .environment = ExecutionEnvironment::Native,
        .endianness = Endianness::Little,
        .addressWidth = AddressWidth::Bits64
    };
    TRILLION_TEST_CHECK(ipad.validate());

    const PlatformTarget chromebook{
        .operatingSystem = OperatingSystem::ChromeOS,
        .architecture = CpuArchitecture::X86_64,
        .deviceClass = DeviceClass::Laptop,
        .environment = ExecutionEnvironment::Native,
        .endianness = Endianness::Little,
        .addressWidth = AddressWidth::Bits64
    };
    TRILLION_TEST_CHECK(chromebook.validate());

    const PlatformTarget handheld{
        .operatingSystem = OperatingSystem::Linux,
        .architecture = CpuArchitecture::X86_64,
        .deviceClass = DeviceClass::GamingHandheld,
        .environment = ExecutionEnvironment::Native,
        .endianness = Endianness::Little,
        .addressWidth = AddressWidth::Bits64
    };
    TRILLION_TEST_CHECK(handheld.validate());

    const PlatformTarget xr{
        .operatingSystem = OperatingSystem::VisionOS,
        .architecture = CpuArchitecture::Arm64,
        .deviceClass = DeviceClass::XR,
        .environment = ExecutionEnvironment::Native,
        .endianness = Endianness::Little,
        .addressWidth = AddressWidth::Bits64
    };
    TRILLION_TEST_CHECK(xr.validate());

    const PlatformTarget cloud{
        .operatingSystem = OperatingSystem::Linux,
        .architecture = CpuArchitecture::Arm64,
        .deviceClass = DeviceClass::CloudInstance,
        .environment = ExecutionEnvironment::Cloud,
        .endianness = Endianness::Little,
        .addressWidth = AddressWidth::Bits64
    };
    TRILLION_TEST_CHECK(cloud.validate());
}

} // namespace

int main() {
    testMobileProfile();
    testBrowserProfile();
    testHeadlessServerProfile();
    testLimitsFailClosed();
    testCapabilityExtensions();
    testAdditionalDeviceClasses();
    return 0;
}
