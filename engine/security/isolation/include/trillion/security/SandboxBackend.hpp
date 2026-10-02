#pragma once

#include "trillion/security/FilesystemBroker.hpp"
#include "trillion/security/Isolation.hpp"

#include <string>
#include <vector>

namespace trillion::security {

struct WorkloadSpec {
    std::string workloadId;
    std::string executable;

    // Writable filesystem space owned by this workload. The path must be
    // issued by FilesystemBroker with Write access before a backend can use it.
    BrokeredFilesystemPath sandboxRoot;

    // Additional read-only paths issued by FilesystemBroker with Read access.
    std::vector<BrokeredFilesystemPath> readOnlyPaths;
};

class SandboxBackend {
public:
    virtual ~SandboxBackend() = default;

    [[nodiscard]] virtual std::string name() const = 0;
    [[nodiscard]] virtual IsolationCapabilities capabilities() const = 0;
    [[nodiscard]] virtual bool launch(const WorkloadSpec& workload) = 0;
    virtual void terminate(const std::string& workloadId) = 0;
};

} // namespace trillion::security
