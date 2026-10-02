#pragma once

#include "trillion/security/Isolation.hpp"

#include <string>
#include <vector>

namespace trillion::security {

struct WorkloadSpec {
    std::string workloadId;
    std::string executable;

    // Writable filesystem space owned by this workload. Native backends must
    // deny filesystem access by default and explicitly grant only the runtime
    // paths required to execute plus this root.
    std::string sandboxRoot;

    // Additional read-only paths explicitly granted by the engine/broker.
    std::vector<std::string> readOnlyPaths;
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
