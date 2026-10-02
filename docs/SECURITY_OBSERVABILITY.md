# First-Party Security Observability

TrillionEngine owns its security observability authority.

The machine-readable contract is:

`security/observability-boundary.json`

## First-party-only rule

The engine core and security path must not depend on external security SDKs, observability SDKs, security agents, collectors, remote policy services, or provider credentials.

Security policy, isolation decisions, recovery authority, signing authority, repository-administration authority, and security-event recording remain under TrillionEngine control.

A future decision to export selected telemetry outside the engine must be designed as a separate boundary. It must not place external code or credentials inside the trusted core merely to obtain monitoring.

## Security event journal

The intended first-party design is a local TrillionEngine security-event journal with an allowlisted schema, integrity chaining, bounded retention, and append-only behavior where the host platform can support it.

The architecture reserves explicit event classes for sandbox launch denial, sandbox integrity failure, filesystem access denial, privileged capability denial, external-package revocation or evidence failure, recovery-health failure, and repository-governance failure.

Lower-trust workloads submit events through a first-party broker. They do not receive direct access to security storage, owner credentials, signing material, recovery material, or repository administration.

## Data minimization

Security event payloads use an allowlist. Secret values, private keys, authentication tokens, payment credentials, owner recovery codes, and raw user content are forbidden unless a future narrowly scoped feature explicitly changes that policy with its own review.

Security and recovery failure events must not disappear because of ordinary sampling.

## External export

External export is disabled by default.

If a future external export is ever approved, it must sit outside the trusted security authority and consume sanitized first-party events through a deliberately narrow boundary. TrillionEngine must continue to operate securely if that external system is unavailable or removed.
