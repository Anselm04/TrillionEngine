#include "trillion/security/FilesystemBroker.hpp"

#if defined(_WIN32)
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#elif defined(__unix__) || defined(__APPLE__) || defined(__ANDROID__)
#include <sys/stat.h>
#endif

#include <stdexcept>
#include <system_error>
#include <utility>
#include <vector>

namespace trillion::security {
namespace {

struct FilesystemObjectIdentity {
    bool available{false};
    std::uint64_t device{0};
    std::uint64_t object{0};
};

FilesystemObjectIdentity readObjectIdentity(
    const std::filesystem::path& path) noexcept {
#if defined(_WIN32)
    const HANDLE handle = CreateFileW(
        path.c_str(),
        FILE_READ_ATTRIBUTES,
        FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
        nullptr,
        OPEN_EXISTING,
        FILE_FLAG_BACKUP_SEMANTICS,
        nullptr);
    if (handle == INVALID_HANDLE_VALUE) {
        return {};
    }

    BY_HANDLE_FILE_INFORMATION information{};
    const BOOL success =
        GetFileInformationByHandle(handle, &information);
    CloseHandle(handle);
    if (!success) {
        return {};
    }

    const std::uint64_t object =
        (static_cast<std::uint64_t>(information.nFileIndexHigh) << 32U) |
        static_cast<std::uint64_t>(information.nFileIndexLow);
    return FilesystemObjectIdentity{
        true,
        static_cast<std::uint64_t>(information.dwVolumeSerialNumber),
        object
    };
#elif defined(__unix__) || defined(__APPLE__) || defined(__ANDROID__)
    struct stat information {};
    if (::stat(path.c_str(), &information) != 0) {
        return {};
    }

    return FilesystemObjectIdentity{
        true,
        static_cast<std::uint64_t>(information.st_dev),
        static_cast<std::uint64_t>(information.st_ino)
    };
#else
    (void)path;
    return {};
#endif
}

std::filesystem::path resolveForPolicy(
    const std::filesystem::path& input,
    std::error_code& error) {
    error.clear();

    if (input.empty()) {
        error = std::make_error_code(std::errc::invalid_argument);
        return {};
    }

    const auto absolute = std::filesystem::absolute(input, error);
    if (error) {
        return {};
    }

    const auto resolved = std::filesystem::weakly_canonical(absolute, error);
    if (error || resolved.empty()) {
        return {};
    }

    return resolved.lexically_normal();
}

bool pathWithin(
    const std::filesystem::path& child,
    const std::filesystem::path& root) {
    auto childIt = child.begin();
    const auto childEnd = child.end();

    for (auto rootIt = root.begin(); rootIt != root.end(); ++rootIt) {
        if (childIt == childEnd || *childIt != *rootIt) {
            return false;
        }
        ++childIt;
    }

    return true;
}

std::size_t pathDepth(const std::filesystem::path& path) noexcept {
    std::size_t depth = 0;
    for (auto it = path.begin(); it != path.end(); ++it) {
        ++depth;
    }
    return depth;
}

bool grantAllows(
    const FilesystemGrant& grant,
    FilesystemAccess access) noexcept {
    switch (access) {
        case FilesystemAccess::Read:
            return grant.allowRead;
        case FilesystemAccess::Write:
            return grant.allowWrite;
        case FilesystemAccess::Create:
            return grant.allowCreate;
        case FilesystemAccess::Remove:
            return grant.allowRemove;
    }
    return false;
}

bool grantAllowsMutableRoot(
    const FilesystemGrant& grant) noexcept {
    return grant.allowRead &&
           grant.allowWrite &&
           grant.allowCreate &&
           grant.allowRemove;
}

const FilesystemGrant* findMostSpecificGrant(
    const FilesystemPolicy& policy,
    const std::filesystem::path& resolvedPath) noexcept {
    const FilesystemGrant* matchingGrant = nullptr;
    std::size_t matchingDepth = 0;

    for (const auto& grant : policy.grants) {
        if (!pathWithin(resolvedPath, grant.root)) {
            continue;
        }

        const auto depth = pathDepth(grant.root);
        if (matchingGrant == nullptr || depth > matchingDepth) {
            matchingGrant = &grant;
            matchingDepth = depth;
        }
    }

    return matchingGrant;
}

FilesystemAuthorization deniedAuthorization(
    FilesystemDecision decision,
    const char* reason) {
    decision.allowed = false;
    decision.resolvedPath.clear();
    decision.reason = reason;
    return FilesystemAuthorization{std::move(decision), {}};
}

BrokeredFilesystemPath makeBrokeredPath(
    const std::filesystem::path& resolvedPath,
    FilesystemAccess access,
    BrokeredPathScope scope,
    bool requireIdentity,
    bool& success) {
    const auto identity = readObjectIdentity(resolvedPath);
    if (requireIdentity && !identity.available) {
        success = false;
        return {};
    }

    success = true;
    return BrokeredFilesystemPath{
        resolvedPath,
        access,
        scope,
        identity.available,
        identity.device,
        identity.object
    };
}

} // namespace

bool BrokeredFilesystemPath::matchesCurrentObject() const noexcept {
    if (!valid()) {
        return false;
    }
    if (!identityAvailable_) {
        return scope_ == BrokeredPathScope::SingleOperation;
    }

    const auto current = readObjectIdentity(resolvedPath_);
    return current.available &&
           current.device == identityDevice_ &&
           current.object == identityObject_;
}

FilesystemBroker::FilesystemBroker(FilesystemPolicy policy)
    : policy_(std::move(policy)) {
    std::error_code error;
    std::vector<std::filesystem::path> canonicalRoots;
    canonicalRoots.reserve(policy_.grants.size());

    for (auto& grant : policy_.grants) {
        const auto resolvedRoot = resolveForPolicy(grant.root, error);
        if (error || resolvedRoot.empty()) {
            throw std::invalid_argument(
                "filesystem grant root could not be resolved safely");
        }

        const bool exists = std::filesystem::exists(resolvedRoot, error);
        if (error || !exists) {
            throw std::invalid_argument(
                "filesystem grant root must already exist");
        }

        const bool isDirectory =
            std::filesystem::is_directory(resolvedRoot, error);
        if (error || !isDirectory) {
            throw std::invalid_argument(
                "filesystem grant root must be a directory");
        }

        for (const auto& existingRoot : canonicalRoots) {
            if (existingRoot == resolvedRoot) {
                throw std::invalid_argument(
                    "duplicate canonical filesystem grant root");
            }
        }

        grant.root = resolvedRoot;
        canonicalRoots.push_back(resolvedRoot);
    }
}

const FilesystemPolicy& FilesystemBroker::policy() const noexcept {
    return policy_;
}

FilesystemDecision FilesystemBroker::authorize(
    const std::filesystem::path& requestedPath,
    FilesystemAccess access) const {
    std::error_code error;
    const auto resolved = resolveForPolicy(requestedPath, error);
    if (error || resolved.empty()) {
        return FilesystemDecision{
            false,
            {},
            "filesystem path could not be resolved safely",
            access
        };
    }

    const auto* matchingGrant =
        findMostSpecificGrant(policy_, resolved);

    if (matchingGrant != nullptr) {
        if (!grantAllows(*matchingGrant, access)) {
            return FilesystemDecision{
                false,
                {},
                "requested filesystem operation is not granted",
                access
            };
        }

        return FilesystemDecision{
            true,
            resolved,
            "explicit filesystem grant",
            access
        };
    }

    if (policy_.denyByDefault) {
        return FilesystemDecision{
            false,
            {},
            "deny-by-default filesystem policy",
            access
        };
    }

    return FilesystemDecision{
        true,
        resolved,
        "policy default allows access",
        access
    };
}

FilesystemAuthorization FilesystemBroker::authorizePath(
    const std::filesystem::path& requestedPath,
    FilesystemAccess access) const {
    auto decision = authorize(requestedPath, access);
    if (!decision.allowed || decision.resolvedPath.empty()) {
        return FilesystemAuthorization{
            std::move(decision),
            {}
        };
    }

    const auto* matchingGrant =
        findMostSpecificGrant(policy_, decision.resolvedPath);
    if (matchingGrant == nullptr ||
        !grantAllows(*matchingGrant, access)) {
        return deniedAuthorization(
            std::move(decision),
            "brokered path requires an explicit filesystem grant");
    }

    bool success = false;
    auto path = makeBrokeredPath(
        decision.resolvedPath,
        access,
        BrokeredPathScope::SingleOperation,
        false,
        success);
    if (!success) {
        return deniedAuthorization(
            std::move(decision),
            "brokered path could not be created safely");
    }

    return FilesystemAuthorization{
        std::move(decision),
        std::move(path)
    };
}

FilesystemAuthorization FilesystemBroker::authorizeReadOnlyPath(
    const std::filesystem::path& requestedPath) const {
    auto decision = authorize(requestedPath, FilesystemAccess::Read);
    if (!decision.allowed || decision.resolvedPath.empty()) {
        return FilesystemAuthorization{
            std::move(decision),
            {}
        };
    }

    const auto* matchingGrant =
        findMostSpecificGrant(policy_, decision.resolvedPath);
    if (matchingGrant == nullptr ||
        !matchingGrant->allowRead) {
        return deniedAuthorization(
            std::move(decision),
            "read-only path requires an explicit read grant");
    }

    std::error_code error;
    if (!std::filesystem::exists(decision.resolvedPath, error) ||
        error) {
        return deniedAuthorization(
            std::move(decision),
            "read-only path must resolve to an existing object");
    }

    bool success = false;
    auto path = makeBrokeredPath(
        decision.resolvedPath,
        FilesystemAccess::Read,
        BrokeredPathScope::ReadOnly,
        true,
        success);
    if (!success) {
        return deniedAuthorization(
            std::move(decision),
            "read-only path identity could not be established");
    }

    return FilesystemAuthorization{
        std::move(decision),
        std::move(path)
    };
}

FilesystemAuthorization FilesystemBroker::authorizeMutableRoot(
    const std::filesystem::path& requestedPath) const {
    auto decision = authorize(requestedPath, FilesystemAccess::Write);
    if (!decision.allowed || decision.resolvedPath.empty()) {
        return FilesystemAuthorization{
            std::move(decision),
            {}
        };
    }

    const auto* matchingGrant =
        findMostSpecificGrant(policy_, decision.resolvedPath);
    if (matchingGrant == nullptr ||
        !grantAllowsMutableRoot(*matchingGrant)) {
        return deniedAuthorization(
            std::move(decision),
            "mutable root requires explicit read/write/create/remove grants");
    }

    std::error_code error;
    if (!std::filesystem::is_directory(
            decision.resolvedPath,
            error) ||
        error) {
        return deniedAuthorization(
            std::move(decision),
            "mutable root must resolve to an existing directory");
    }

    bool success = false;
    auto path = makeBrokeredPath(
        decision.resolvedPath,
        FilesystemAccess::Write,
        BrokeredPathScope::MutableRoot,
        true,
        success);
    if (!success) {
        return deniedAuthorization(
            std::move(decision),
            "mutable root identity could not be established");
    }

    return FilesystemAuthorization{
        std::move(decision),
        std::move(path)
    };
}

bool FilesystemBroker::revalidate(
    const FilesystemDecision& decision) const {
    if (!decision.allowed || decision.resolvedPath.empty()) {
        return false;
    }

    const auto current =
        authorize(decision.resolvedPath, decision.access);
    if (!current.allowed || current.resolvedPath.empty()) {
        return false;
    }

    return current.resolvedPath == decision.resolvedPath;
}

bool FilesystemBroker::revalidate(
    const BrokeredFilesystemPath& path) const {
    if (!path.valid() || !path.matchesCurrentObject()) {
        return false;
    }

    FilesystemAuthorization current;
    switch (path.scope()) {
        case BrokeredPathScope::SingleOperation:
            current = authorizePath(path.path(), path.access());
            break;
        case BrokeredPathScope::ReadOnly:
            current = authorizeReadOnlyPath(path.path());
            break;
        case BrokeredPathScope::MutableRoot:
            current = authorizeMutableRoot(path.path());
            break;
    }

    return current.decision.allowed &&
           current.path.valid() &&
           current.path.scope() == path.scope() &&
           current.path.path() == path.path();
}

} // namespace trillion::security
