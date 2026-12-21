# TrillionEngine Security Posture

TrillionEngine uses a single machine-readable security posture contract to stop independent security controls from drifting apart.

The contract is:

`security/security-posture-contract.json`

The verifier is:

`scripts/verify_security_posture.py`

The dedicated CI gate is:

`Security posture invariants`

## What the posture gate protects

The gate cross-checks repository governance, the Pit Bull isolation policy, universal deny-by-default filesystem policy, the third-party security boundary, supply-chain rules, recovery requirements, observability authority boundaries, native security regression tests, and SHA-pinned GitHub Actions.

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

The required merge check set includes the posture gate itself and seven essential checks. The verifier separately enforces the complete 17-check release qualification inventory, with exact-revision and success requirements. Full CI continues on PRs and main. Integration is not release approval. GitHub administrator enforcement remains separate.

## Recovery

GitHub Actions artifacts are explicitly treated as the same failure domain as GitHub. Production-recoverable status requires two independently administered, encrypted, restore-tested off-site copies plus the other controls in the recovery requirements.

## Observability

Datadog, Sentry, or another provider may receive narrow telemetry, but observability is never granted signing, recovery, repository-administration, owner-identity, payment, or secret-store authority.

An observability outage must not disable sandboxing, recovery, filesystem isolation, or other security enforcement.
