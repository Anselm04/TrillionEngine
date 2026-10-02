#pragma once

#include "trillion/security/FilesystemBroker.hpp"
#include "trillion/security/Isolation.hpp"

#include <string>
#include <vector>

namespace trillion::security {

struct WorkloadSpec {
    std::string workloadId;
    std::string executable;

    // Writable workload-owned directory. This must be a MutableRoot token
    // issued by FilesystemBroker only after explicit read/write/create/remove
    // grants have all been verified.
    BrokeredFilesystemPath sandboxRoot;

    // Additional read-only paths. These must be ReadOnly tokens issued by
    // FilesystemBroker from explicit read grants.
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
