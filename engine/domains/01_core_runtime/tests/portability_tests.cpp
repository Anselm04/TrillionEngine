#include "trillion/core/foundation/NativeTarget.hpp"
#include "../../../../tests/TestSupport.hpp"
#include "trillion/core/foundation/PlatformTarget.hpp"


namespace {

using namespace trillion::core::foundation;

void testNativeTargetIsValid() {
    const auto target = detectNativeBuildTarget();
    const auto validation = target.validate();

    TRILLION_TEST_CHECK(validation);
    TRILLION_TEST_CHECK(target.endianness != Endianness::Unknown);
    TRILLION_TEST_CHECK(target.addressWidth != AddressWidth::Unknown);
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
    TRILLION_TEST_CHECK(windowsLaptop.validate());

    const PlatformTarget ipad{
        .operatingSystem = OperatingSystem::IPadOS,
        .architecture = CpuArchitecture::Arm64,
        .deviceClass = DeviceClass::Tablet,
        .environment = ExecutionEnvironment::Native,
        .endianness = Endianness::Little,
        .addressWidth = AddressWidth::Bits64
    };
    TRILLION_TEST_CHECK(ipad.validate());

    const PlatformTarget androidPhone{
        .operatingSystem = OperatingSystem::Android,
        .architecture = CpuArchitecture::Arm64,
        .deviceClass = DeviceClass::Phone,
        .environment = ExecutionEnvironment::Native,
        .endianness = Endianness::Little,
        .addressWidth = AddressWidth::Bits64
    };
    TRILLION_TEST_CHECK(androidPhone.validate());

    const PlatformTarget chromebook{
        .operatingSystem = OperatingSystem::ChromeOS,
        .architecture = CpuArchitecture::Arm64,
        .deviceClass = DeviceClass::Laptop,
        .environment = ExecutionEnvironment::Native,
        .endianness = Endianness::Little,
        .addressWidth = AddressWidth::Bits64
    };
    TRILLION_TEST_CHECK(chromebook.validate());

    const PlatformTarget browser{
        .operatingSystem = OperatingSystem::Web,
        .architecture = CpuArchitecture::Wasm32,
        .deviceClass = DeviceClass::Browser,
        .environment = ExecutionEnvironment::Browser,
        .endianness = Endianness::Little,
        .addressWidth = AddressWidth::Bits32
    };
    TRILLION_TEST_CHECK(browser.validate());

    const PlatformTarget headlessServer{
        .operatingSystem = OperatingSystem::Linux,
        .architecture = CpuArchitecture::X86_64,
        .deviceClass = DeviceClass::Server,
        .environment = ExecutionEnvironment::Headless,
        .endianness = Endianness::Little,
        .addressWidth = AddressWidth::Bits64
    };
    TRILLION_TEST_CHECK(headlessServer.validate());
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

    TRILLION_TEST_CHECK(future.validate());

    future.platformId.clear();
    TRILLION_TEST_CHECK(!future.validate());
}

void testInvalidTargetsFailClosed() {
    const PlatformTarget empty{};
    const auto result = empty.validate();
    TRILLION_TEST_CHECK(!result);
    TRILLION_TEST_CHECK(result.error() != nullptr);
    TRILLION_TEST_CHECK(result.error()->code == ErrorCode::InvalidArgument);
}

void testRestrictedConsoleTargets() {
    const PlatformTarget playStation{
        .operatingSystem = OperatingSystem::PlayStation,
        .architecture = CpuArchitecture::X86_64,
        .deviceClass = DeviceClass::Console,
        .environment = ExecutionEnvironment::Native,
        .endianness = Endianness::Little,
        .addressWidth = AddressWidth::Bits64,
        .platformId = "sony.playstation"
    };
    TRILLION_TEST_CHECK(playStation.validate());

    const PlatformTarget xbox{
        .operatingSystem = OperatingSystem::Xbox,
        .architecture = CpuArchitecture::X86_64,
        .deviceClass = DeviceClass::Console,
        .environment = ExecutionEnvironment::Native,
        .endianness = Endianness::Little,
        .addressWidth = AddressWidth::Bits64,
        .platformId = "microsoft.xbox"
    };
    TRILLION_TEST_CHECK(xbox.validate());

    const PlatformTarget nintendo{
        .operatingSystem = OperatingSystem::Nintendo,
        .architecture = CpuArchitecture::Arm64,
        .deviceClass = DeviceClass::Console,
        .environment = ExecutionEnvironment::Native,
        .endianness = Endianness::Little,
        .addressWidth = AddressWidth::Bits64,
        .platformId = "nintendo.console"
    };
    TRILLION_TEST_CHECK(nintendo.validate());
}

} // namespace

int main() {
    testNativeTargetIsValid();
    testRepresentativeTargets();
    testFutureCustomTarget();
    testInvalidTargetsFailClosed();
    testRestrictedConsoleTargets();
    return 0;
}
