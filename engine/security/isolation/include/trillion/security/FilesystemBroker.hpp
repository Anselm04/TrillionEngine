#pragma once

#include <filesystem>
#include <string>
#include <utility>
#include <vector>

namespace trillion::security {

enum class FilesystemAccess {
    Read,
    Write,
    Create,
    Remove
};

enum class BrokeredPathScope {
    SingleOperation,
    ReadOnly,
    MutableRoot
};

struct FilesystemGrant {
    std::filesystem::path root;
    bool allowRead{false};
    bool allowWrite{false};
    bool allowCreate{false};
    bool allowRemove{false};
};

struct FilesystemPolicy {
    bool denyByDefault{true};
    std::vector<FilesystemGrant> grants;
};

struct FilesystemDecision {
    bool allowed{false};
    std::filesystem::path resolvedPath;
    std::string reason;
    FilesystemAccess access{FilesystemAccess::Read};
};

class BrokeredFilesystemPath final {
public:
    BrokeredFilesystemPath() = default;

    [[nodiscard]] bool valid() const noexcept {
        return !resolvedPath_.empty();
    }

    [[nodiscard]] const std::filesystem::path& path() const noexcept {
        return resolvedPath_;
    }

    [[nodiscard]] FilesystemAccess access() const noexcept {
        return access_;
    }

    [[nodiscard]] BrokeredPathScope scope() const noexcept {
        return scope_;
    }

    [[nodiscard]] bool allows(FilesystemAccess access) const noexcept {
        switch (scope_) {
            case BrokeredPathScope::SingleOperation:
                return access == access_;
            case BrokeredPathScope::ReadOnly:
                return access == FilesystemAccess::Read;
            case BrokeredPathScope::MutableRoot:
                return true;
        }
        return false;
    }

private:
    friend class FilesystemBroker;

    BrokeredFilesystemPath(
        std::filesystem::path resolvedPath,
        FilesystemAccess access,
        BrokeredPathScope scope)
        : resolvedPath_(std::move(resolvedPath)),
          access_(access),
          scope_(scope) {}

    std::filesystem::path resolvedPath_;
    FilesystemAccess access_{FilesystemAccess::Read};
    BrokeredPathScope scope_{BrokeredPathScope::SingleOperation};
};

struct FilesystemAuthorization {
    FilesystemDecision decision;
    BrokeredFilesystemPath path;
};

class FilesystemBroker final {
public:
    explicit FilesystemBroker(FilesystemPolicy policy);

    [[nodiscard]] const FilesystemPolicy& policy() const noexcept;

    [[nodiscard]] FilesystemDecision authorize(
        const std::filesystem::path& requestedPath,
        FilesystemAccess access) const;

    [[nodiscard]] FilesystemAuthorization authorizePath(
        const std::filesystem::path& requestedPath,
        FilesystemAccess access) const;

    [[nodiscard]] FilesystemAuthorization authorizeReadOnlyPath(
        const std::filesystem::path& requestedPath) const;

    [[nodiscard]] FilesystemAuthorization authorizeMutableRoot(
        const std::filesystem::path& requestedPath) const;

    [[nodiscard]] bool revalidate(
        const FilesystemDecision& decision) const;

    [[nodiscard]] bool revalidate(
        const BrokeredFilesystemPath& path) const;

private:
    FilesystemPolicy policy_;
};

} // namespace trillion::security
