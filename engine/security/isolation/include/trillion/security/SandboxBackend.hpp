#pragma once

#include "trillion/security/Isolation.hpp"

#include <string>

namespace trillion::security {

struct WorkloadSpec {
    std::string workloadId;
    std::string executable;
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
