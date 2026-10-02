#include "trillion/third_party/Gatekeeper.hpp"

#include <algorithm>
#include <cctype>
#include <utility>

namespace trillion::third_party {
namespace {

bool containsCapability(
    const std::vector<Capability>& allowed,
    Capability requested) {
    return std::find(allowed.begin(), allowed.end(), requested) != allowed.end();
}

bool isSha256(const std::string& value) {
    return value.size() == 64 &&
           std::all_of(value.begin(), value.end(), [](unsigned char ch) {
               return std::isxdigit(ch) != 0;
           });
}

void reject(
    GateDecision& decision,
    RejectionCode code,
    std::string detail) {
    decision.rejections.push_back(Rejection{code, std::move(detail)});
}

} // namespace

GateDecision Gatekeeper::evaluate(
    const AdapterManifest& manifest,
    const SecurityPolicy& policy) const {
    GateDecision decision;
    decision.effectiveMode = ExecutionMode::OutOfProcessSandbox;

    if (manifest.adapterId.empty() || manifest.vendorId.empty() ||
        manifest.version.empty() || manifest.revocationId.empty()) {
        reject(decision, RejectionCode::MissingIdentity,
               "adapterId, vendorId, version and revocationId are required");
    }

    if (!isSha256(manifest.packageDigestSha256)) {
        reject(decision, RejectionCode::InvalidDigest,
               "package digest must be a 64-character SHA-256 hex value");
    }

    if (manifest.api.major != policy.supportedApiMajor) {
        reject(decision, RejectionCode::UnsupportedApi,
               "adapter API major version is not supported");
    }

    if (policy.revokedAdapterIds.contains(manifest.adapterId) ||
        policy.revokedPackageDigests.contains(manifest.packageDigestSha256) ||
        (!manifest.revocationId.empty() &&
         policy.revokedRevocationIds.contains(manifest.revocationId))) {
        reject(decision, RejectionCode::Revoked,
               "adapter or package is revoked");
    }

    if (policy.requireSignature && !manifest.signatureVerified) {
        reject(decision, RejectionCode::MissingSignature,
               "package signature verification is required");
    }

    if (policy.requireProvenance && !manifest.provenanceVerified) {
        reject(decision, RejectionCode::MissingProvenance,
               "build provenance verification is required");
    }

    if (policy.requireSbom && !manifest.sbomPresent) {
        reject(decision, RejectionCode::MissingSbom,
               "SBOM evidence is required");
    }

    if (policy.requireVulnerabilityScan && !manifest.vulnerabilityScanPassed) {
        reject(decision, RejectionCode::VulnerabilityScanRequired,
               "vulnerability scan must pass");
    }

    if (policy.requireLicenseApproval && !manifest.licenseApproved) {
        reject(decision, RejectionCode::LicenseApprovalRequired,
               "commercial/legal approval is required");
    }

    if (manifest.executionMode == ExecutionMode::InProcessNative) {
        const bool firstParty = manifest.trustTier == TrustTier::FirstParty;
        const bool certifiedException =
            manifest.trustTier == TrustTier::CertifiedPartner &&
            policy.allowCertifiedPartnerInProcess &&
            manifest.nativeExceptionApproved;

        if (!firstParty && !certifiedException) {
            reject(decision, RejectionCode::InProcessDenied,
                   "third-party native code defaults to out-of-process sandbox execution");
        } else {
            decision.effectiveMode = ExecutionMode::InProcessNative;
        }
    }

    for (const Capability capability : manifest.requestedCapabilities) {
        if (isNeverGrantable(capability)) {
            reject(decision, RejectionCode::PrivilegedCapabilityForbidden,
                   "requested capability is permanently isolated from third-party code");
            continue;
        }

        if (!containsCapability(policy.allowedCapabilities, capability)) {
            reject(decision, RejectionCode::CapabilityDenied,
                   "requested capability is not permitted by current policy");
        }
    }

    decision.allowed = decision.rejections.empty();
    return decision;
}

} // namespace trillion::third_party
