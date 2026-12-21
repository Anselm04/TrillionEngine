#!/usr/bin/env python3
import json
import re
import sys
from pathlib import Path

ROOT = Path(sys.argv[1] if len(sys.argv) > 1 else ".").resolve()

def load(rel):
    path = ROOT / rel
    if not path.is_file():
        raise AssertionError(f"missing required file: {rel}")
    return json.loads(path.read_text(encoding="utf-8"))

def text(rel):
    path = ROOT / rel
    if not path.is_file():
        raise AssertionError(f"missing required file: {rel}")
    return path.read_text(encoding="utf-8", errors="strict")

contract = load("security/security-posture-contract.json")
assert contract["schema_version"] == 1
assert contract["engine"] == "TrillionEngine"

for rel in contract["required_files"]:
    path = ROOT / rel
    assert path.is_file() and path.stat().st_size > 0, f"missing/empty required posture file: {rel}"

branch = load("security/main-branch-protection.json")
required_checks = set(contract["required_branch_checks"])
actual_checks = set(branch["required_status_checks"]["contexts"])
# Owner-approved engineering gates are distinct from the full release inventory.
essential_merge_checks = {
    "Native test / Linux x86-64",
    "Sanitizers / Linux x86-64",
    "Source security and policy validation",
    "Hardened Linux build",
    "Clang static analysis",
    "CodeQL / C++",
    "Validate recovery foundation",
    "Security posture invariants",
}
full_release_checks = {
    "Native test / Linux x86-64",
    "Native test / Windows x86-64",
    "Native test / macOS native",
    "Cross compile / Linux ARM64",
    "Cross compile / Linux RISC-V64",
    "Cross compile / Android arm64-v8a",
    "Cross compile / Android x86_64",
    "Cross compile / WebAssembly",
    "Cross compile / Windows ARM64",
    "Cross compile / Apple mobile ARM64",
    "Sanitizers / Linux x86-64",
    "Source security and policy validation",
    "Hardened Linux build",
    "Clang static analysis",
    "CodeQL / C++",
    "Validate recovery foundation",
    "Security posture invariants",
}
assert required_checks == actual_checks == essential_merge_checks, "merge gate policy drift"
assert len(branch["required_status_checks"]["contexts"]) == len(actual_checks), "duplicate merge contexts"
release = branch["release_qualification"]
assert set(contract["required_release_checks"]) == set(release["required_contexts"]) == full_release_checks
assert len(release["required_contexts"]) == len(full_release_checks), "duplicate release contexts"
assert actual_checks.issubset(full_release_checks)
assert release["require_exact_candidate_revision"] is True
assert release["require_success"] is True
assert release["missing_or_failed_blocks_release"] is True
assert branch["required_status_checks"]["strict"] is True
assert branch["pull_request"]["required"] is True
assert branch["enforce_admins"] is True
assert branch["allow_force_pushes"] is False
assert branch["allow_deletions"] is False

third_party = load("security/third-party-security-policy.json")
never = set(third_party["never_directly_grant"])
required_never = {
    "secret-store",
    "signing-authority",
    "recovery-control",
    "payment-credentials",
    "owner-identity",
    "repository-administration",
    "host-process-memory",
    "arbitrary-host-execution",
}
assert third_party["default_execution_mode"] == "out-of-process-sandbox"
assert required_never.issubset(never), (
    "third-party policy lost privileged denials: "
    + ", ".join(sorted(required_never - never))
)

sandbox = load("security/third-party-sandbox-profile.json")
assert sandbox["execution"]["default"] == "out-of-process"
assert sandbox["execution"]["inherit_environment"] is False
assert sandbox["execution"]["inherit_secrets"] is False
assert sandbox["execution"]["inherit_signing_material"] is False
assert sandbox["execution"]["inherit_recovery_credentials"] is False
assert sandbox["filesystem"]["default"] == "deny"
assert sandbox["network"]["default"] == "deny"
assert sandbox["resources"]["cpu_limit_required"] is True
assert sandbox["resources"]["memory_limit_required"] is True
assert sandbox["resources"]["execution_timeout_required"] is True
assert sandbox["ipc"]["capability_check_per_session"] is True
assert sandbox["ipc"]["reject_unknown_messages"] is True
assert sandbox["ipc"]["size_limits_required"] is True
assert sandbox["ipc"]["rate_limits_required"] is True

device_fs = load("security/device-filesystem-isolation.json")
assert device_fs["invariants"]["default_access"] == "deny"
assert device_fs["invariants"]["explicit_grants_required"] is True
assert device_fs["invariants"]["engine_filesystem_broker_required"] is True
assert device_fs["invariants"]["path_traversal_rejected"] is True
assert device_fs["invariants"]["missing_platform_enforcement_fails_closed"] is True
platforms = device_fs["platforms"]
platform_names = [item["platform"] for item in platforms]
assert len(platform_names) == len(set(platform_names)), "duplicate device filesystem platform entries"
for required in ("windows", "linux", "macos", "android", "ios-ipados", "web-wasm", "playstation", "xbox", "nintendo"):
    assert required in platform_names, f"missing device filesystem platform: {required}"

supply = load("security/supply-chain-policy.json")
rules = supply["rules"]
assert rules["github_actions_pinned_to_full_sha"] is True
assert rules["secret_values_in_repository_forbidden"] is True
assert rules["recovery_path_required_before_production_dependence"] is True
assert rules["dependency_origin_and_license_required"] is True

recovery = load("recovery/security-recovery-requirements.json")
required_recovery = {item["id"]: item for item in recovery["required_controls"]}
for rid in (
    "protected-main",
    "dual-independent-offsite",
    "immutable-retention",
    "independent-recovery-alerting",
    "known-good-artifact-recovery",
    "measured-recovery-objectives",
    "clean-room-total-loss-drill",
):
    assert rid in required_recovery, f"missing recovery control: {rid}"
assert required_recovery["protected-main"]["verification"] == "GitHub repository administration evidence"
assert required_recovery["protected-main"]["current_state"], "protected-main state must be explicit"

providers = load("recovery/provider-inventory.json")
provider_by_id = {item["id"]: item for item in providers["providers"]}
assert "offsite-a" in provider_by_id and "offsite-b" in provider_by_id
assert provider_by_id["github-actions-recovery-artifacts"].get("independent") is False
for offsite in ("offsite-a", "offsite-b"):
    props = set(provider_by_id[offsite]["required_properties"])
    assert "immutable-retention" in props
    assert "audit-logs" in props

observability = load("security/observability-boundary.json")
inv = observability["invariants"]
assert observability["providers"]["datadog"]["authority"] == "telemetry-only"
assert observability["providers"]["sentry"]["authority"] == "telemetry-only"
assert inv["engine_startup_must_not_require_observability_provider"] is True
assert inv["security_policy_must_not_be_fetched_from_observability_provider"] is True
assert inv["provider_outage_must_not_disable_isolation"] is True
assert inv["provider_outage_must_not_disable_recovery"] is True
assert inv["no_signing_authority"] is True
assert inv["no_recovery_authority"] is True
assert inv["secret_values_forbidden_in_event_payloads"] is True
assert inv["security_and_recovery_failures_must_not_be_sampled_away"] is True

isolation_source = text("engine/security/isolation/src/Isolation.cpp")
for control in (
    "FilesystemDenyByDefault",
    "NetworkDenyByDefault",
    "EnvironmentScrubbed",
    "SecretInheritanceBlocked",
    "ChildProcessRestricted",
    "CpuQuota",
    "MemoryQuota",
    "ExecutionTimeout",
    "IpcMessageValidation",
    "IpcSizeLimit",
    "IpcRateLimit",
    "CrashContainment",
    "AuditTrail",
):
    assert f"IsolationControl::{control}" in isolation_source, f"Pit Bull default lost control: {control}"

cmake = text("CMakeLists.txt")
for target in (
    "trillion_isolation_security_tests",
    "trillion_filesystem_broker_tests",
    "trillion_native_sandbox_backend_tests",
    "trillion_third_party_boundary_tests",
):
    assert target in cmake, f"security regression target missing from CMake: {target}"

action_ref = re.compile(r"^\s*uses:\s*([^\s#]+)", re.MULTILINE)
for workflow in sorted((ROOT / ".github/workflows").glob("*.yml")):
    content = workflow.read_text(encoding="utf-8")
    for match in action_ref.finditer(content):
        ref = match.group(1)
        if ref.startswith("./"):
            continue
        assert "@" in ref, f"{workflow}: action without ref: {ref}"
        version = ref.rsplit("@", 1)[1]
        assert re.fullmatch(r"[0-9a-f]{40}", version), (
            f"{workflow}: action not pinned to full commit SHA: {ref}"
        )

print("TrillionEngine security posture invariants verified.")
