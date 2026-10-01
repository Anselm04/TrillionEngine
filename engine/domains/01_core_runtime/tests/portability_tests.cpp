#include "trillion/core/foundation/NativeTarget.hpp"
#include "trillion/core/foundation/PlatformTarget.hpp"

#include <cassert>

namespace {

using namespace trillion::core::foundation;

void testNativeTargetIsValid() {
    const auto target = detectNativeBuildTarget();
    const auto validation = target.validate();

    assert(validation);
    assert(target.endianness != Endianness::Unknown);
    assert(target.addressWidth != AddressWidth::Unknown);
}

void testRepresentativeTargets() {
    const PlatformTarget windowsLaptop{
        .operatingSystem = OperatingSystem::Windows,
        .architecture = CpuArchitecture::X86_64,
        .deviceClass = DeviceClass::Laptop,
        .environment = ExecutionEnvironment::Native,
        .endianness = Endianness::Little,
        .addressWidth = AddressWidth::Bits64
    };
    assert(windowsLaptop.validate());

    const PlatformTarget ipad{
        .operatingSystem = OperatingSystem::IPadOS,
        .architecture = CpuArchitecture::Arm64,
        .deviceClass = DeviceClass::Tablet,
        .environment = ExecutionEnvironment::Native,
        .endianness = Endianness::Little,
        .addressWidth = AddressWidth::Bits64
    };
    assert(ipad.validate());

    const PlatformTarget androidPhone{
        .operatingSystem = OperatingSystem::Android,
        .architecture = CpuArchitecture::Arm64,
        .deviceClass = DeviceClass::Phone,
        .environment = ExecutionEnvironment::Native,
        .endianness = Endianness::Little,
        .addressWidth = AddressWidth::Bits64
    };
    assert(androidPhone.validate());

    const PlatformTarget chromebook{
        .operatingSystem = OperatingSystem::ChromeOS,
        .architecture = CpuArchitecture::Arm64,
        .deviceClass = DeviceClass::Laptop,
        .environment = ExecutionEnvironment::Native,
        .endianness = Endianness::Little,
        .addressWidth = AddressWidth::Bits64
    };
    assert(chromebook.validate());

    const PlatformTarget browser{
        .operatingSystem = OperatingSystem::Web,
        .architecture = CpuArchitecture::Wasm32,
        .deviceClass = DeviceClass::Browser,
        .environment = ExecutionEnvironment::Browser,
        .endianness = Endianness::Little,
        .addressWidth = AddressWidth::Bits32
    };
    assert(browser.validate());

    const PlatformTarget headlessServer{
        .operatingSystem = OperatingSystem::Linux,
        .architecture = CpuArchitecture::X86_64,
        .deviceClass = DeviceClass::Server,
        .environment = ExecutionEnvironment::Headless,
        .endianness = Endianness::Little,
        .addressWidth = AddressWidth::Bits64
    };
    assert(headlessServer.validate());
}

void testFutureCustomTarget() {
    PlatformTarget future{
        .operatingSystem = OperatingSystem::Custom,
        .architecture = CpuArchitecture::Custom,
        .deviceClass = DeviceClass::Custom,
        .environment = ExecutionEnvironment::Custom,
        .endianness = Endianness::Little,
        .addressWidth = AddressWidth::Bits128,
        .platformId = "trillion.future.platform.v1",
        .architectureId = "trillion.future.cpu.v1"
    };

    assert(future.validate());

    future.platformId.clear();
    assert(!future.validate());
}

void testInvalidTargetsFailClosed() {
    const PlatformTarget empty{};
    const auto result = empty.validate();
    assert(!result);
    assert(result.error() != nullptr);
    assert(result.error()->code == ErrorCode::InvalidArgument);
}

} // namespace

int main() {
    testNativeTargetIsValid();
    testRepresentativeTargets();
    testFutureCustomTarget();
    testInvalidTargetsFailClosed();
    return 0;
}
