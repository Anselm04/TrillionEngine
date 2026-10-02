#pragma once

#include "trillion/third_party/Capability.hpp"

#include <cstdint>
#include <string>
#include <vector>

namespace trillion::third_party {

enum class TrustTier : std::uint8_t {
    Unverified,
    Community,
    CertifiedPartner,
    FirstParty
};

enum class ExecutionMode : std::uint8_t {
    OutOfProcessSandbox,
    InProcessNative
};

struct ApiVersion {
    std::uint16_t major{1};
    std::uint16_t minor{0};
};

struct AdapterManifest {
    std::string adapterId;
    std::string vendorId;
    std::string version;
    std::string packageDigestSha256;
    std::string revocationId;

    ApiVersion api{};
    TrustTier trustTier{TrustTier::Unverified};
    ExecutionMode executionMode{ExecutionMode::OutOfProcessSandbox};

    bool signatureVerified{false};
    bool provenanceVerified{false};
    bool sbomPresent{false};
    bool vulnerabilityScanPassed{false};
    bool licenseApproved{false};
    bool nativeExceptionApproved{false};

    std::vector<Capability> requestedCapabilities;
};

} // namespace trillion::third_party
