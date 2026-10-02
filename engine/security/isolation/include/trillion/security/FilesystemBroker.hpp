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

private:
    friend class FilesystemBroker;

    BrokeredFilesystemPath(
        std::filesystem::path resolvedPath,
        FilesystemAccess access)
        : resolvedPath_(std::move(resolvedPath)),
          access_(access) {}

    std::filesystem::path resolvedPath_;
    FilesystemAccess access_{FilesystemAccess::Read};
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

    [[nodiscard]] bool revalidate(
        const FilesystemDecision& decision) const;

    [[nodiscard]] bool revalidate(
        const BrokeredFilesystemPath& path) const;

private:
    FilesystemPolicy policy_;
};

} // namespace trillion::security
