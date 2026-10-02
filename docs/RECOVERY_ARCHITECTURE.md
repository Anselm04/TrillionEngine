# TrillionEngine Recovery Architecture

## Purpose

This document defines the recovery architecture for TrillionEngine as a game-engine platform, not as a single repository.

The system is designed for recovery from accidental deletion, repository corruption, malware, ransomware, compromised automation, malicious or defective AI-generated changes, credential theft, cloud-provider loss, destructive operator error, supply-chain compromise, or complete loss of the primary development environment.

The recovery design is intentionally broader than the technology currently connected to TrillionEngine. Recovery contracts are reserved before dependencies arrive so future infrastructure can be attached without redesigning the safety model.

## Core invariant

A future component may become production-critical only after its recovery class is registered and its recovery procedure is testable.

The recovery lifecycle is:

`discover -> snapshot -> identify -> checksum -> encrypt -> replicate -> retrieve -> verify -> restore -> rebuild -> revalidate -> promote`

A backup is not considered recoverable merely because bytes were copied.

## Trust model

Recovery assumes that any one of the following may be compromised or unavailable:

- the primary developer workstation;
- the current GitHub session;
- the GitHub repository;
- an AI coding agent or automation credential;
- one cloud provider;
- one backup location;
- one build environment;
- one deployment target;
- one credential set;
- the current `main` branch.

No recovery decision may trust the newest revision solely because it is newest.

## Source recovery

Every accepted `main` revision must be independently recoverable with:

- complete Git history;
- branches and tags;
- exact commit identity;
- source archive for the exact recovery point;
- reference inventory;
- cryptographic checksums;
- a recovery manifest;
- a clean restore rehearsal;
- CMake configuration;
- full build;
- automated tests.

The repository workflow creates a recovery package after every push to `main` and on a scheduled verification run.

## Independent copies

The architecture supports:

1. primary Git hosting;
2. the CI-hosted verified recovery artifact;
3. independent encrypted off-site target A;
4. independent encrypted off-site target B.

The two off-site targets should not share the same provider/account failure domain when production recovery is enabled.

## Future state classes

The authoritative list is `recovery/recovery-contract.json`.

It deliberately includes recovery classes that may not yet be connected:

- repositories and metadata;
- build artifacts and SDK packages;
- package registries;
- databases and point-in-time recovery;
- object storage;
- queues and event streams;
- caches;
- secrets and credentials;
- owner identity and access;
- signing keys and trust roots;
- cloud/deployment systems;
- DNS and domains;
- payments and commerce;
- external integrations;
- telemetry and incident evidence;
- restricted console environments;
- generated games and AppForge products;
- infrastructure definitions;
- unknown future technology.

## Hostile-event recovery

If compromise is suspected:

1. Freeze deployment and publishing authority.
2. Preserve evidence before cleanup where safe.
3. Treat current credentials as untrusted until reviewed or rotated.
4. Identify a known-good recovery SHA from independent evidence.
5. Retrieve an independent encrypted recovery package.
6. Verify checksum and recovery manifest before extraction.
7. Restore into a clean environment.
8. Run Git integrity verification.
9. Configure and build TrillionEngine from scratch.
10. Run the complete automated test suite and sanitizer checks.
11. Recreate provider credentials rather than reusing suspicious ones.
12. Reconnect external services one recovery class at a time.
13. Promote only after the rebuilt system passes verification.

## AI-threat boundary

AI systems may assist with recovery analysis and code generation but must not be the sole trust authority for:

- selecting the recovery point;
- exposing backup decryption keys;
- rotating owner credentials;
- approving production promotion;
- restoring signing authority;
- changing recovery policy.

Recovery secrets must not be placed in prompts, source control, issue bodies, pull requests, build logs or generated artifacts.

## Restricted platform material

Recovery for console platforms must preserve TrillionEngine-owned integration code, configuration identities and certification evidence while respecting platform-holder restrictions. Proprietary SDK content must only be backed up where the applicable license and platform-holder rules permit it.

## Recovery objectives

Initial repository targets:

- RPO: one accepted `main` commit.
- RTO target: under 15 minutes from a verified repository recovery package when replacement source control and required credentials are available.

These are targets, not claims of guaranteed recovery time.

The measured result from clean recovery drills is authoritative.

Future infrastructure classes must declare their own RPO/RTO before production dependence.

## Recovery drills

Repository recovery should be exercised automatically on every recovery workflow execution.

A full total-loss drill should additionally prove:

- recovery without trusting an existing local checkout;
- recovery from an independent storage provider;
- clean build and automated tests;
- owner access recovery;
- credential rotation path;
- deployment reconstruction;
- restoration of each connected stateful dependency;
- measured recovery time;
- documented gaps.

A dependency is not production-recoverable until its drill is repeatable.
