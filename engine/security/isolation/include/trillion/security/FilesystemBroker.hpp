#pragma once

#include <filesystem>
#include <string>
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
};

class FilesystemBroker final {
public:
    explicit FilesystemBroker(FilesystemPolicy policy);

    [[nodiscard]] const FilesystemPolicy& policy() const noexcept;

    [[nodiscard]] FilesystemDecision authorize(
        const std::filesystem::path& requestedPath,
        FilesystemAccess access) const;

private:
    FilesystemPolicy policy_;
};

} // namespace trillion::security
