#include "trillion/security/FilesystemBroker.hpp"

#include <stdexcept>
#include <system_error>
#include <utility>

namespace trillion::security {
namespace {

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

} // namespace

FilesystemBroker::FilesystemBroker(FilesystemPolicy policy)
    : policy_(std::move(policy)) {
    std::error_code error;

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

        grant.root = resolvedRoot;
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

    const FilesystemGrant* matchingGrant = nullptr;
    std::size_t matchingDepth = 0;

    for (const auto& grant : policy_.grants) {
        if (!pathWithin(resolved, grant.root)) {
            continue;
        }

        const auto depth = pathDepth(grant.root);
        if (matchingGrant == nullptr || depth > matchingDepth) {
            matchingGrant = &grant;
            matchingDepth = depth;
        }
    }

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

    const auto resolvedPath = decision.resolvedPath;
    return FilesystemAuthorization{
        std::move(decision),
        BrokeredFilesystemPath{resolvedPath, access}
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
    if (!path.valid()) {
        return false;
    }

    const auto current = authorize(path.path(), path.access());
    return current.allowed &&
           current.resolvedPath == path.path();
}

} // namespace trillion::security
