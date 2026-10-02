# TrillionEngine Third-Party Security Model

## Purpose

Third-party integrations are expected to be commercially useful and replaceable without becoming trusted engine internals.

The permanent architecture rule is:

**TrillionEngine owns the interface. Third parties implement adapters behind that interface.**

## One-way plug boundary

Third-party code must not receive pointers/references to unrestricted engine internals.

The preferred execution model is:

```text
Third-party package
      |
      | signed/versioned adapter protocol
      v
Sandboxed adapter process
      |
      | capability-limited broker requests
      v
TrillionEngine broker/gatekeeper
      |
      v
Explicit engine services
```

The engine decides what services exist, which capability is granted and when access is revoked.

The adapter cannot elevate itself.

## Default sandbox rule

Community, unverified and Certified Partner executable integrations default to **out-of-process** execution.

This is important because loading arbitrary native code into the engine process defeats meaningful sandboxing: native code in the same process could access process memory or make operating-system calls independently of a friendly plugin API.

An in-process native adapter is therefore an exception, not the standard path.

## Capability model

Third parties request capabilities. TrillionEngine grants only the subset allowed by policy.

Examples of brokered capabilities include:

- logging;
- telemetry submission;
- reading permitted project assets;
- writing derived build assets;
- network access through an engine broker;
- GPU/audio/input/cloud/commerce broker services.

The following are permanently outside the third-party capability model:

- raw secret store;
- signing authority;
- disaster-recovery control;
- raw payment credentials;
- owner identity;
- GitHub/repository administration;
- raw host-process memory;
- arbitrary execution on the host.

A commercial contract or certification does not override these boundaries.

## Package admission

Executable third-party packages must provide verifiable evidence for:

1. immutable package identity/digest;
2. package signature;
3. build provenance;
4. SBOM;
5. vulnerability scan;
6. license/commercial approval;
7. engine API compatibility;
8. revocation identifier.

Failure is fail-closed.

## Revocation without unnecessary disruption

The security system must be strict without making routine outages painful.

For that reason:

- ordinary startup should rely on locally verifiable signed package evidence;
- a transient certification/marketplace outage should not automatically disable a previously valid package;
- revocation policy should be signed and cacheable;
- critical compromise may trigger immediate quarantine;
- contractual/non-security deprecation should normally support a controlled transition window;
- a replacement adapter can be designated;
- engine-facing interfaces remain stable so another provider can be swapped in.

## Quarantine

When suspicious behavior is detected, an adapter can be moved into quarantine without modifying the engine core.

Quarantine may deny:
- process launch;
- selected broker capabilities;
- network broker access;
- package updates;
- marketplace distribution.

The package identity and incident evidence should be preserved for investigation.

## Future OS sandbox implementations

The cross-platform adapter contract is implemented before choosing OS-specific containment.

Future platform backends may use the strongest suitable mechanisms available, such as process isolation, restricted tokens/users, filesystem namespaces, syscall restrictions, sandbox profiles, job objects, containers/VMs or platform-specific app sandbox facilities.

The contract must remain portable so stronger future isolation can replace current implementations without changing third-party APIs.
