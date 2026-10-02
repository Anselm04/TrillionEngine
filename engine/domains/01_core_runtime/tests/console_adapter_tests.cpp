#include "trillion/core/foundation/ConsolePlatformAdapter.hpp"
#include "../../../../tests/TestSupport.hpp"

#include <string>

namespace {

using namespace trillion::core::foundation;

class TestConsoleAdapter final : public IConsolePlatformAdapter {
public:
    explicit TestConsoleAdapter(ConsoleAdapterDescriptor descriptor)
        : descriptor_(std::move(descriptor)) {
        switch (descriptor_.family) {
        case ConsoleFamily::Xbox:
            target_.operatingSystem = OperatingSystem::Xbox;
            break;
        case ConsoleFamily::PlayStation:
            target_.operatingSystem = OperatingSystem::PlayStation;
            break;
        case ConsoleFamily::Nintendo:
            target_.operatingSystem = OperatingSystem::Nintendo;
            break;
        }

        target_.architecture = CpuArchitecture::Custom;
        target_.deviceClass = DeviceClass::Console;
        target_.environment = ExecutionEnvironment::Native;
        target_.endianness = Endianness::Little;
        target_.addressWidth = AddressWidth::Bits64;
        target_.platformId = descriptor_.stableId;
        target_.architectureId = "vendor.official.architecture";
    }

    const ConsoleAdapterDescriptor& descriptor() const noexcept override {
        return descriptor_;
    }

    const PlatformTarget& target() const noexcept override {
        return target_;
    }

    const CapabilitySet& capabilities() const noexcept override {
        return capabilities_;
    }

    Result<void> bindOfficialSdk(const ConsoleSdkBinding& binding) override {
        if (binding.sdkName.empty() ||
            binding.sdkVersion.empty() ||
            binding.toolchainId.empty()) {
            return Result<void>::failure(Error::make(
                ErrorCode::InvalidArgument,
                "Official console SDK binding is incomplete."));
        }

        bound_ = true;
        return Result<void>::success();
    }

    Result<void> initializePlatformServices() override {
        if (!bound_) {
            return Result<void>::failure(Error::make(
                ErrorCode::InvalidState,
                "Console platform services require an SDK binding first."));
        }

        initialized_ = true;
        return Result<void>::success();
    }

    Result<void> suspendPlatformServices() override {
        if (!initialized_) {
            return Result<void>::failure(Error::make(
                ErrorCode::InvalidState,
                "Cannot suspend an uninitialized console adapter."));
        }
        return Result<void>::success();
    }

    Result<void> resumePlatformServices() override {
        if (!initialized_) {
            return Result<void>::failure(Error::make(
                ErrorCode::InvalidState,
                "Cannot resume an uninitialized console adapter."));
        }
        return Result<void>::success();
    }

    Result<void> shutdownPlatformServices() override {
        initialized_ = false;
        return Result<void>::success();
    }

private:
    ConsoleAdapterDescriptor descriptor_;
    PlatformTarget target_{};
    CapabilitySet capabilities_{};
    bool bound_{false};
    bool initialized_{false};
};

void testDescriptors() {
    const auto xbox = makeXboxAdapterDescriptor();
    const auto playStation = makePlayStationAdapterDescriptor();
    const auto nintendo = makeNintendoAdapterDescriptor();

    TRILLION_TEST_CHECK(xbox.validate());
    TRILLION_TEST_CHECK(playStation.validate());
    TRILLION_TEST_CHECK(nintendo.validate());

    TRILLION_TEST_CHECK(xbox.family == ConsoleFamily::Xbox);
    TRILLION_TEST_CHECK(playStation.family == ConsoleFamily::PlayStation);
    TRILLION_TEST_CHECK(nintendo.family == ConsoleFamily::Nintendo);

    TRILLION_TEST_CHECK(xbox.certification == ConsoleCertificationState::SdkRequired);
    TRILLION_TEST_CHECK(playStation.certification == ConsoleCertificationState::SdkRequired);
    TRILLION_TEST_CHECK(nintendo.certification == ConsoleCertificationState::SdkRequired);

    TRILLION_TEST_CHECK(xbox.stableId != playStation.stableId);
    TRILLION_TEST_CHECK(playStation.stableId != nintendo.stableId);
    TRILLION_TEST_CHECK(xbox.stableId != nintendo.stableId);
}

void testLifecycleRequiresOfficialBinding() {
    TestConsoleAdapter adapter(makeXboxAdapterDescriptor());

    TRILLION_TEST_CHECK(adapter.target().validate());
    TRILLION_TEST_CHECK(!adapter.initializePlatformServices());

    ConsoleSdkBinding incomplete{
        .family = ConsoleFamily::Xbox
    };
    TRILLION_TEST_CHECK(!adapter.bindOfficialSdk(incomplete));

    ConsoleSdkBinding complete{
        .family = ConsoleFamily::Xbox,
        .sdkName = "official-sdk-placeholder",
        .sdkVersion = "approved-version",
        .toolchainId = "official-toolchain"
    };
    TRILLION_TEST_CHECK(adapter.bindOfficialSdk(complete));
    TRILLION_TEST_CHECK(adapter.initializePlatformServices());
    TRILLION_TEST_CHECK(adapter.suspendPlatformServices());
    TRILLION_TEST_CHECK(adapter.resumePlatformServices());
    TRILLION_TEST_CHECK(adapter.shutdownPlatformServices());
}

void testAllFamiliesUseSameCoreSocket() {
    TestConsoleAdapter xbox(makeXboxAdapterDescriptor());
    TestConsoleAdapter playStation(makePlayStationAdapterDescriptor());
    TestConsoleAdapter nintendo(makeNintendoAdapterDescriptor());

    IConsolePlatformAdapter* adapters[]{
        &xbox,
        &playStation,
        &nintendo
    };

    for (const auto* adapter : adapters) {
        TRILLION_TEST_CHECK(adapter->descriptor().validate());
        TRILLION_TEST_CHECK(adapter->target().deviceClass == DeviceClass::Console);
        TRILLION_TEST_CHECK(adapter->descriptor().adapterApiVersion.major == 1U);
    }
}

} // namespace

int main() {
    testDescriptors();
    testLifecycleRequiresOfficialBinding();
    testAllFamiliesUseSameCoreSocket();
    return 0;
}
