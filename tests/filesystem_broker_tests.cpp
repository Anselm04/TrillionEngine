#include "TestSupport.hpp"
#include "trillion/security/DeviceFilesystemIsolation.hpp"
#include "trillion/security/FilesystemBroker.hpp"

#include <filesystem>
#include <fstream>
#include <stdexcept>
#include <system_error>
#include <utility>

using namespace trillion::security;

int main() {
    namespace fs = std::filesystem;

    const auto base =
        fs::temp_directory_path() / "trillion-filesystem-broker-tests";
    const auto allowed = base / "allowed";
    const auto outside = base / "outside";
    const auto readOnly = base / "read-only";
    const auto mutableRoot = base / "mutable-root";
    const auto restricted = allowed / "restricted";

    std::error_code error;
    fs::remove_all(base, error);
    error.clear();

    fs::create_directories(allowed, error);
    TRILLION_TEST_CHECK(!error);
    fs::create_directories(outside, error);
    TRILLION_TEST_CHECK(!error);
    fs::create_directories(readOnly, error);
    TRILLION_TEST_CHECK(!error);
    fs::create_directories(mutableRoot, error);
    TRILLION_TEST_CHECK(!error);
    fs::create_directories(restricted, error);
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
    policy.grants.push_back({
        mutableRoot,
        true,
        true,
        true,
        true
    });
    policy.grants.push_back({
        restricted,
        true,
        false,
        false,
        false
    });

    FilesystemBroker broker(std::move(policy));

    const auto createDecision =
        broker.authorize(
            allowed / "asset.bin",
            FilesystemAccess::Create);
    TRILLION_TEST_CHECK(createDecision.allowed);
    TRILLION_TEST_CHECK(!createDecision.resolvedPath.empty());
    TRILLION_TEST_CHECK(broker.revalidate(createDecision));

    const auto shadowedMutableRoot =
        broker.authorizeMutableRoot(allowed);
    TRILLION_TEST_CHECK(!shadowedMutableRoot.decision.allowed);
    TRILLION_TEST_CHECK(!shadowedMutableRoot.path.valid());

    const auto writableRoot =
        broker.authorizeMutableRoot(mutableRoot);
    TRILLION_TEST_CHECK(writableRoot.decision.allowed);
    TRILLION_TEST_CHECK(writableRoot.path.valid());
    TRILLION_TEST_CHECK(
        writableRoot.path.scope() == BrokeredPathScope::MutableRoot);
    TRILLION_TEST_CHECK(
        writableRoot.path.allows(FilesystemAccess::Read));
    TRILLION_TEST_CHECK(
        writableRoot.path.allows(FilesystemAccess::Write));
    TRILLION_TEST_CHECK(
        writableRoot.path.allows(FilesystemAccess::Create));
    TRILLION_TEST_CHECK(
        writableRoot.path.allows(FilesystemAccess::Remove));
    TRILLION_TEST_CHECK(broker.revalidate(writableRoot.path));


    const auto pendingAnchor = allowed / "pending-anchor";
    const auto pendingAnchorOld = allowed / "pending-anchor-old";
    const auto pendingTarget =
        pendingAnchor / "future-directory" / "asset.bin";
    fs::create_directories(pendingAnchor, error);
    TRILLION_TEST_CHECK(!error);

    const auto pendingAuthorization =
        broker.authorizePath(
            pendingTarget,
            FilesystemAccess::Create);
    TRILLION_TEST_CHECK(pendingAuthorization.decision.allowed);
    TRILLION_TEST_CHECK(pendingAuthorization.path.valid());
    TRILLION_TEST_CHECK(!pendingAuthorization.path.identityBound());
    TRILLION_TEST_CHECK(
        pendingAuthorization.path.matchesCurrentObject());
    TRILLION_TEST_CHECK(
        broker.revalidate(pendingAuthorization.path));

    fs::rename(pendingAnchor, pendingAnchorOld, error);
    TRILLION_TEST_CHECK(!error);
    fs::create_directories(pendingAnchor, error);
    TRILLION_TEST_CHECK(!error);

    TRILLION_TEST_CHECK(
        !pendingAuthorization.path.matchesCurrentObject());
    TRILLION_TEST_CHECK(
        !broker.revalidate(pendingAuthorization.path));

    TRILLION_TEST_CHECK(
        broker.authorize(
            allowed / "new-directory" / "new-asset.bin",
            FilesystemAccess::Create).allowed);

    TRILLION_TEST_CHECK(
        broker.authorize(
            allowed / "asset.bin",
            FilesystemAccess::Write).allowed);

    const auto outsideDecision =
        broker.authorize(
            outside / "stolen.bin",
            FilesystemAccess::Read);
    TRILLION_TEST_CHECK(!outsideDecision.allowed);
    TRILLION_TEST_CHECK(outsideDecision.resolvedPath.empty());
    TRILLION_TEST_CHECK(!broker.revalidate(outsideDecision));

    const auto deniedPath =
        broker.authorizePath(
            outside / "stolen.bin",
            FilesystemAccess::Read);
    TRILLION_TEST_CHECK(!deniedPath.decision.allowed);
    TRILLION_TEST_CHECK(!deniedPath.path.valid());
    TRILLION_TEST_CHECK(!broker.revalidate(deniedPath.path));

    TRILLION_TEST_CHECK(
        broker.authorize(
            readOnly / "reference.dat",
            FilesystemAccess::Read).allowed);

    TRILLION_TEST_CHECK(
        !broker.authorize(
            readOnly / "reference.dat",
            FilesystemAccess::Write).allowed);

    const auto readOnlyToken =
        broker.authorizeReadOnlyPath(readOnly);
    TRILLION_TEST_CHECK(readOnlyToken.decision.allowed);
    TRILLION_TEST_CHECK(readOnlyToken.path.valid());
    TRILLION_TEST_CHECK(
        readOnlyToken.path.scope() == BrokeredPathScope::ReadOnly);
    TRILLION_TEST_CHECK(
        readOnlyToken.path.allows(FilesystemAccess::Read));
    TRILLION_TEST_CHECK(
        !readOnlyToken.path.allows(FilesystemAccess::Write));
    TRILLION_TEST_CHECK(
        !readOnlyToken.path.allows(FilesystemAccess::Create));
    TRILLION_TEST_CHECK(
        !readOnlyToken.path.allows(FilesystemAccess::Remove));

    const auto traversal =
        allowed / ".." / "outside" / "escape.dat";
    TRILLION_TEST_CHECK(
        !broker.authorize(
            traversal,
            FilesystemAccess::Create).allowed);

    TRILLION_TEST_CHECK(
        broker.authorize(
            restricted / "reference.dat",
            FilesystemAccess::Read).allowed);
    TRILLION_TEST_CHECK(
        !broker.authorize(
            restricted / "protected.dat",
            FilesystemAccess::Write).allowed);
    TRILLION_TEST_CHECK(
        !broker.authorize(
            restricted / "protected.dat",
            FilesystemAccess::Create).allowed);
    TRILLION_TEST_CHECK(
        !broker.authorize(
            restricted / "protected.dat",
            FilesystemAccess::Remove).allowed);

    const auto emptyDecision =
        broker.authorize({}, FilesystemAccess::Read);
    TRILLION_TEST_CHECK(!emptyDecision.allowed);
    TRILLION_TEST_CHECK(emptyDecision.resolvedPath.empty());
    TRILLION_TEST_CHECK(!broker.revalidate(emptyDecision));

    const auto escapeLink = allowed / "escape-link";
    fs::create_directory_symlink(outside, escapeLink, error);
    if (!error) {
        TRILLION_TEST_CHECK(
            !broker.authorize(
                escapeLink / "outside.dat",
                FilesystemAccess::Read).allowed);
        TRILLION_TEST_CHECK(
            !broker.authorize(
                escapeLink / "created.dat",
                FilesystemAccess::Create).allowed);
    }
    error.clear();

    const auto raceDirectory = allowed / "race";
    const auto raceFile = raceDirectory / "payload.dat";
    fs::create_directories(raceDirectory, error);
    TRILLION_TEST_CHECK(!error);
    {
        std::ofstream file(raceFile);
        file << "approved";
    }

    const auto raceDecision =
        broker.authorize(raceFile, FilesystemAccess::Read);
    const auto raceAuthorization =
        broker.authorizePath(raceFile, FilesystemAccess::Read);
    TRILLION_TEST_CHECK(raceDecision.allowed);
    TRILLION_TEST_CHECK(raceAuthorization.decision.allowed);
    TRILLION_TEST_CHECK(raceAuthorization.path.valid());
    TRILLION_TEST_CHECK(broker.revalidate(raceDecision));
    TRILLION_TEST_CHECK(broker.revalidate(raceAuthorization.path));

    fs::remove(raceFile, error);
    TRILLION_TEST_CHECK(!error);
    fs::remove(raceDirectory, error);
    TRILLION_TEST_CHECK(!error);
    fs::create_directory_symlink(outside, raceDirectory, error);
    if (!error) {
        TRILLION_TEST_CHECK(!broker.revalidate(raceDecision));
        TRILLION_TEST_CHECK(
            !broker.revalidate(raceAuthorization.path));
    }
    error.clear();

    const auto identityPath = allowed / "identity-bound";
    const auto identityOriginal = allowed / "identity-original";
    fs::create_directories(identityPath, error);
    TRILLION_TEST_CHECK(!error);

    const auto identityAuthorization =
        broker.authorizeReadOnlyPath(identityPath);
    TRILLION_TEST_CHECK(identityAuthorization.decision.allowed);
    TRILLION_TEST_CHECK(identityAuthorization.path.valid());
    TRILLION_TEST_CHECK(identityAuthorization.path.identityBound());
    TRILLION_TEST_CHECK(
        identityAuthorization.path.matchesCurrentObject());
    TRILLION_TEST_CHECK(
        broker.revalidate(identityAuthorization.path));

    fs::rename(identityPath, identityOriginal, error);
    TRILLION_TEST_CHECK(!error);
    fs::create_directories(identityPath, error);
    TRILLION_TEST_CHECK(!error);

    TRILLION_TEST_CHECK(
        !identityAuthorization.path.matchesCurrentObject());
    TRILLION_TEST_CHECK(
        !broker.revalidate(identityAuthorization.path));

    bool rejectedMissingGrantRoot = false;
    try {
        FilesystemPolicy unsafePolicy;
        unsafePolicy.grants.push_back({
            base / "does-not-exist",
            true,
            true,
            true,
            true
        });
        [[maybe_unused]] FilesystemBroker unsafeBroker(
            std::move(unsafePolicy));
    } catch (const std::invalid_argument&) {
        rejectedMissingGrantRoot = true;
    }
    TRILLION_TEST_CHECK(rejectedMissingGrantRoot);

    bool rejectedFileGrantRoot = false;
    const auto fileRoot = base / "not-a-directory";
    {
        std::ofstream file(fileRoot);
        file << "not a grant directory";
    }
    try {
        FilesystemPolicy unsafePolicy;
        unsafePolicy.grants.push_back({
            fileRoot,
            true,
            false,
            false,
            false
        });
        [[maybe_unused]] FilesystemBroker unsafeBroker(
            std::move(unsafePolicy));
    } catch (const std::invalid_argument&) {
        rejectedFileGrantRoot = true;
    }
    TRILLION_TEST_CHECK(rejectedFileGrantRoot);

    bool rejectedDuplicateCanonicalRoot = false;
    try {
        FilesystemPolicy duplicatePolicy;
        duplicatePolicy.grants.push_back({
            allowed,
            true,
            true,
            true,
            true
        });
        duplicatePolicy.grants.push_back({
            allowed / ".",
            true,
            false,
            false,
            false
        });
        [[maybe_unused]] FilesystemBroker duplicateBroker(
            std::move(duplicatePolicy));
    } catch (const std::invalid_argument&) {
        rejectedDuplicateCanonicalRoot = true;
    }
    TRILLION_TEST_CHECK(rejectedDuplicateCanonicalRoot);

    FilesystemPolicy writeOnlyRootPolicy;
    writeOnlyRootPolicy.grants.push_back({
        outside,
        true,
        true,
        false,
        false
    });
    FilesystemBroker writeOnlyRootBroker(
        std::move(writeOnlyRootPolicy));
    const auto insufficientMutableRoot =
        writeOnlyRootBroker.authorizeMutableRoot(outside);
    TRILLION_TEST_CHECK(!insufficientMutableRoot.decision.allowed);
    TRILLION_TEST_CHECK(!insufficientMutableRoot.path.valid());

    bool rejectedPermissivePolicy = false;
    try {
        FilesystemPolicy permissivePolicy;
        permissivePolicy.denyByDefault = false;
        [[maybe_unused]] FilesystemBroker permissiveBroker(
            std::move(permissivePolicy));
    } catch (const std::invalid_argument&) {
        rejectedPermissivePolicy = true;
    }
    TRILLION_TEST_CHECK(rejectedPermissivePolicy);

    const auto model = currentDeviceFilesystemIsolationModel();
    TRILLION_TEST_CHECK(model.denyByDefaultRequired);
    TRILLION_TEST_CHECK(model.brokerRequired);

    fs::remove_all(base, error);
    TRILLION_TEST_CHECK(!error);

    return 0;
}
