#pragma once

#include "trillion/third_party/Capability.hpp"

#include <string>
#include <unordered_set>
#include <vector>

namespace trillion::third_party {

struct SecurityPolicy {
    std::uint16_t supportedApiMajor{1};
    bool requireSignature{true};
    bool requireProvenance{true};
    bool requireSbom{true};
    bool requireVulnerabilityScan{true};
    bool requireLicenseApproval{true};
    bool allowCertifiedPartnerInProcess{false};

    std::vector<Capability> allowedCapabilities{
        Capability::Logging,
        Capability::TelemetrySubmit,
        Capability::ReadProjectAssets,
        Capability::WriteDerivedAssets,
        Capability::NetworkBrokered,
        Capability::GpuBrokered,
        Capability::AudioBrokered,
        Capability::InputBrokered,
        Capability::CloudBrokered,
        Capability::CommerceBrokered
    };

    std::unordered_set<std::string> revokedAdapterIds;
    std::unordered_set<std::string> revokedPackageDigests;
    std::unordered_set<std::string> revokedRevocationIds;
};

} // namespace trillion::third_party
