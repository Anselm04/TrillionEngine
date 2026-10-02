#pragma once

#include "trillion/third_party/Manifest.hpp"
#include "trillion/third_party/Policy.hpp"

#include <string>
#include <vector>

namespace trillion::third_party {

enum class RejectionCode {
    MissingIdentity,
    InvalidDigest,
    UnsupportedApi,
    Revoked,
    MissingSignature,
    MissingProvenance,
    MissingSbom,
    VulnerabilityScanRequired,
    LicenseApprovalRequired,
    InProcessDenied,
    CapabilityDenied,
    PrivilegedCapabilityForbidden
};

struct Rejection {
    RejectionCode code;
    std::string detail;
};

struct GateDecision {
    bool allowed{false};
    ExecutionMode effectiveMode{ExecutionMode::OutOfProcessSandbox};
    std::vector<Rejection> rejections;
};

class Gatekeeper {
public:
    [[nodiscard]] GateDecision evaluate(
        const AdapterManifest& manifest,
        const SecurityPolicy& policy) const;
};

} // namespace trillion::third_party
