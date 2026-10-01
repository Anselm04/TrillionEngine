#include "trillion/core/foundation/ConsolePlatformAdapter.hpp"

#include <cassert>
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

    assert(xbox.validate());
    assert(playStation.validate());
    assert(nintendo.validate());

    assert(xbox.family == ConsoleFamily::Xbox);
    assert(playStation.family == ConsoleFamily::PlayStation);
    assert(nintendo.family == ConsoleFamily::Nintendo);

    assert(xbox.certification == ConsoleCertificationState::SdkRequired);
    assert(playStation.certification == ConsoleCertificationState::SdkRequired);
    assert(nintendo.certification == ConsoleCertificationState::SdkRequired);

    assert(xbox.stableId != playStation.stableId);
    assert(playStation.stableId != nintendo.stableId);
    assert(xbox.stableId != nintendo.stableId);
}

void testLifecycleRequiresOfficialBinding() {
    TestConsoleAdapter adapter(makeXboxAdapterDescriptor());

    assert(adapter.target().validate());
    assert(!adapter.initializePlatformServices());

    ConsoleSdkBinding incomplete{
        .family = ConsoleFamily::Xbox
    };
    assert(!adapter.bindOfficialSdk(incomplete));

    ConsoleSdkBinding complete{
        .family = ConsoleFamily::Xbox,
        .sdkName = "official-sdk-placeholder",
        .sdkVersion = "approved-version",
        .toolchainId = "official-toolchain"
    };
    assert(adapter.bindOfficialSdk(complete));
    assert(adapter.initializePlatformServices());
    assert(adapter.suspendPlatformServices());
    assert(adapter.resumePlatformServices());
    assert(adapter.shutdownPlatformServices());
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
        assert(adapter->descriptor().validate());
        assert(adapter->target().deviceClass == DeviceClass::Console);
        assert(adapter->descriptor().adapterApiVersion.major == 1U);
    }
}

} // namespace

int main() {
    testDescriptors();
    testLifecycleRequiresOfficialBinding();
    testAllFamiliesUseSameCoreSocket();
    return 0;
}
