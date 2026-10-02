#include "TestSupport.hpp"
#include "trillion/security/DeviceFilesystemIsolation.hpp"
#include "trillion/security/FilesystemBroker.hpp"

#include <filesystem>
#include <fstream>
#include <string>
#include <utility>

using namespace trillion::security;

int main() {
    namespace fs = std::filesystem;

    const auto base =
        fs::temp_directory_path() / "trillion-filesystem-broker-tests";
    const auto allowed = base / "allowed";
    const auto outside = base / "outside";
    const auto readOnly = base / "read-only";

    std::error_code error;
    fs::remove_all(base, error);
    error.clear();
    fs::create_directories(allowed, error);
    TRILLION_TEST_CHECK(!error);
    fs::create_directories(outside, error);
    TRILLION_TEST_CHECK(!error);
    fs::create_directories(readOnly, error);
    TRILLION_TEST_CHECK(!error);

    FilesystemPolicy policy;
    policy.denyByDefault = true;
    policy.grants.push_back({
        allowed,
        true,
        true,
        true,
        true
    });
    policy.grants.push_back({
        readOnly,
        true,
        false,
        false,
        false
    });

    FilesystemBroker broker(std::move(policy));

    TRILLION_TEST_CHECK(
        broker.authorize(
            allowed / "asset.bin",
            FilesystemAccess::Create).allowed);

    TRILLION_TEST_CHECK(
        broker.authorize(
            allowed / "asset.bin",
            FilesystemAccess::Write).allowed);

    TRILLION_TEST_CHECK(
        !broker.authorize(
            outside / "stolen.bin",
            FilesystemAccess::Read).allowed);

    TRILLION_TEST_CHECK(
        broker.authorize(
            readOnly / "reference.dat",
            FilesystemAccess::Read).allowed);

    TRILLION_TEST_CHECK(
        !broker.authorize(
            readOnly / "reference.dat",
            FilesystemAccess::Write).allowed);

    const auto traversal =
        allowed / ".." / "outside" / "escape.dat";
    TRILLION_TEST_CHECK(
        !broker.authorize(
            traversal,
            FilesystemAccess::Create).allowed);

    const auto model = currentDeviceFilesystemIsolationModel();
    TRILLION_TEST_CHECK(model.denyByDefaultRequired);
    TRILLION_TEST_CHECK(model.brokerRequired);

    fs::remove_all(base, error);
    TRILLION_TEST_CHECK(!error);

    return 0;
}
