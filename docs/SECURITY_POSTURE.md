# TrillionEngine Security Posture

TrillionEngine uses a single machine-readable security posture contract to stop independent security controls from drifting apart.

The contract is:

`security/security-posture-contract.json`

The verifier is:

`scripts/verify_security_posture.py`

The dedicated CI gate is:

`Security posture invariants`

## What the posture gate protects

The gate cross-checks repository governance, the Pit Bull isolation policy, universal deny-by-default filesystem policy, the external-code security boundary, supply-chain rules, recovery requirements, first-party observability authority, native security regression tests, and SHA-pinned GitHub Actions.

It is intentionally stricter than a documentation check. A document can describe a control without implementing it, so the verifier checks the machine-readable policy and selected implementation seams together.

## Evidence language

The repository uses these distinctions consistently:

- **architecture-reserved** is not implemented;
- **toolchain-compiled** is not runtime verified;
- **configured** is not restore tested;
- **documented** is not enforced;
- a **green check** proves only the behavior exercised by that check.

The posture verifier must never rewrite those distinctions merely to make a dashboard or report green.

## Governance

The desired `main` protection remains defined in `security/main-branch-protection.json`. The posture gate verifies the intended rule set, but it does not pretend source code can replace GitHub's repository-administration enforcement.

The required check set includes the posture gate itself so that, once GitHub's external branch protection is active, weakening the posture contract requires passing the posture verifier.

## Recovery

GitHub Actions artifacts are explicitly treated as the same failure domain as GitHub. Production-recoverable status requires independently controlled recovery media or stores plus the other controls in the recovery requirements.

## First-party security authority

Security observability is owned by TrillionEngine. The trusted core does not depend on external security or observability SDKs, agents, collectors, remote policy services, or provider credentials.

Any future external telemetry export must remain outside the trusted authority boundary and must never be required for sandboxing, recovery, filesystem isolation, signing, or security-policy enforcement.
