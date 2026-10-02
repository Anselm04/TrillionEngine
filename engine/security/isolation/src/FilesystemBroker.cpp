#include "trillion/security/FilesystemBroker.hpp"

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

    const auto absolute =
        std::filesystem::absolute(input, error).lexically_normal();
    if (error) {
        return {};
    }

    if (std::filesystem::exists(absolute, error)) {
        if (error) {
            return {};
        }
        return std::filesystem::weakly_canonical(absolute, error);
    }
    error.clear();

    auto parent = absolute.parent_path();
    if (parent.empty()) {
        parent = ".";
    }

    const auto canonicalParent =
        std::filesystem::weakly_canonical(parent, error);
    if (error) {
        return {};
    }

    return (canonicalParent / absolute.filename()).lexically_normal();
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
    : policy_(std::move(policy)) {}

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
            "filesystem path could not be resolved safely"
        };
    }

    for (const auto& grant : policy_.grants) {
        const auto grantRoot = resolveForPolicy(grant.root, error);
        if (error || grantRoot.empty()) {
            error.clear();
            continue;
        }

        if (pathWithin(resolved, grantRoot)) {
            if (!grantAllows(grant, access)) {
                return FilesystemDecision{
                    false,
                    resolved,
                    "requested filesystem operation is not granted"
                };
            }

            return FilesystemDecision{
                true,
                resolved,
                "explicit filesystem grant"
            };
        }
    }

    if (policy_.denyByDefault) {
        return FilesystemDecision{
            false,
            resolved,
            "deny-by-default filesystem policy"
        };
    }

    return FilesystemDecision{
        true,
        resolved,
        "policy default allows access"
    };
}

} // namespace trillion::security
