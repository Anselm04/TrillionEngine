# Security Observability Boundary

TrillionEngine treats observability as an evidence destination, not as a privileged control plane.

The machine-readable contract is:

`security/observability-boundary.json`

## Provider-neutral design

Datadog and Sentry are reserved as optional provider adapters. No TrillionEngine adapter for either provider is claimed implemented by this contract. Neither is a required runtime dependency and neither may become an authority for engine startup, isolation policy, signing, recovery, payments, repository administration, or owner identity.

This keeps the engine secure if an observability provider is unavailable, compromised, replaced, or commercially unsuitable.

## Security events

The architecture reserves explicit event classes for sandbox launch denial, sandbox integrity failure, filesystem access denial, privileged capability denial, third-party revocation/evidence failure, recovery-health failure, and repository-governance failure.

Lower-trust workloads must submit telemetry through a brokered path rather than receiving direct provider credentials.

## Data minimization

Security telemetry uses an allowlist. Secret values, private keys, authentication tokens, payment credentials, owner recovery codes, and raw user content are forbidden unless a future narrowly scoped feature explicitly changes that policy with its own review.

Security and recovery failure events must not disappear because of ordinary sampling.

## Evidence

A provider is described as configured or healthy only after live provider evidence exists. Repository policy alone is not evidence that a Datadog service, Sentry project, monitor, alert route, or dashboard is operational.
