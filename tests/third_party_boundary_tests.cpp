#include "TestSupport.hpp"
#include "trillion/third_party/Gatekeeper.hpp"

using trillion::third_party::AdapterManifest;
using trillion::third_party::Capability;
using trillion::third_party::ExecutionMode;
using trillion::third_party::Gatekeeper;
using trillion::third_party::SecurityPolicy;
using trillion::third_party::TrustTier;

namespace {

AdapterManifest validPartnerManifest() {
    AdapterManifest manifest;
    manifest.adapterId = "partner.example.renderer";
    manifest.vendorId = "partner.example";
    manifest.version = "1.0.0";
    manifest.packageDigestSha256 =
        "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa";
    manifest.revocationId = "revocation-partner-example-renderer";
    manifest.trustTier = TrustTier::CertifiedPartner;
    manifest.executionMode = ExecutionMode::OutOfProcessSandbox;
    manifest.signatureVerified = true;
    manifest.provenanceVerified = true;
    manifest.sbomPresent = true;
    manifest.vulnerabilityScanPassed = true;
    manifest.licenseApproved = true;
    manifest.requestedCapabilities = {
        Capability::Logging,
        Capability::GpuBrokered
    };
    return manifest;
}

} // namespace

int main() {
    Gatekeeper gatekeeper;
    SecurityPolicy policy;

    {
        const auto decision = gatekeeper.evaluate(validPartnerManifest(), policy);
        TRILLION_TEST_CHECK(decision.allowed);
        TRILLION_TEST_CHECK(
            decision.effectiveMode == ExecutionMode::OutOfProcessSandbox);
    }

    {
        auto manifest = validPartnerManifest();
        manifest.packageDigestSha256 = "not-a-valid-digest";
        const auto decision = gatekeeper.evaluate(manifest, policy);
        TRILLION_TEST_CHECK(!decision.allowed);
    }

    {
        auto manifest = validPartnerManifest();
        manifest.revocationId.clear();
        const auto decision = gatekeeper.evaluate(manifest, policy);
        TRILLION_TEST_CHECK(!decision.allowed);
    }

    {
        auto manifest = validPartnerManifest();
        manifest.requestedCapabilities.push_back(Capability::SigningAuthority);
        const auto decision = gatekeeper.evaluate(manifest, policy);
        TRILLION_TEST_CHECK(!decision.allowed);
    }

    {
        auto manifest = validPartnerManifest();
        manifest.requestedCapabilities.push_back(Capability::RecoveryControl);
        const auto decision = gatekeeper.evaluate(manifest, policy);
        TRILLION_TEST_CHECK(!decision.allowed);
    }

    {
        auto manifest = validPartnerManifest();
        manifest.executionMode = ExecutionMode::InProcessNative;
        const auto decision = gatekeeper.evaluate(manifest, policy);
        TRILLION_TEST_CHECK(!decision.allowed);
    }

    {
        auto manifest = validPartnerManifest();
        manifest.executionMode = ExecutionMode::InProcessNative;
        manifest.nativeExceptionApproved = true;
        policy.allowCertifiedPartnerInProcess = true;
        const auto decision = gatekeeper.evaluate(manifest, policy);
        TRILLION_TEST_CHECK(decision.allowed);
        TRILLION_TEST_CHECK(
            decision.effectiveMode == ExecutionMode::InProcessNative);
    }

    {
        auto manifest = validPartnerManifest();
        policy.revokedPackageDigests.insert(manifest.packageDigestSha256);
        const auto decision = gatekeeper.evaluate(manifest, policy);
        TRILLION_TEST_CHECK(!decision.allowed);
    }

    {
        SecurityPolicy strictPolicy;
        auto manifest = validPartnerManifest();
        manifest.signatureVerified = false;
        const auto decision = gatekeeper.evaluate(manifest, strictPolicy);
        TRILLION_TEST_CHECK(!decision.allowed);
    }

    return 0;
}
