# TrillionEngine Security Threat Model

## Scope

This threat model covers the engine source, build chain, CI, recovery system, generated artifacts, future SDK/plugin ecosystem, platform adapters, cloud services, AppForge/RideGlobal integrations, and future production dependencies.

It is intentionally forward-looking. A system does not need to exist today to have its trust boundary reserved.

## Assets requiring protection

- source history and known-good commit identity;
- build and release artifacts;
- recovery packages and recovery evidence;
- owner and repository administration;
- signing and attestation authority;
- future platform-holder/console credentials and permitted SDK material;
- future databases, object stores, queues and cloud infrastructure;
- future commerce and entitlement state;
- future AppForge/RideGlobal generated products;
- telemetry, crash evidence and security logs;
- intellectual property and licensed third-party content.

## Adversaries and failure sources

- external attackers;
- compromised developer credentials;
- malicious or compromised dependency maintainers;
- compromised CI/action dependencies;
- malicious plugins or mods;
- poisoned assets or generated projects;
- malicious or defective AI-generated changes;
- insider misuse;
- ransomware/malware;
- compromised cloud/provider accounts;
- accidental destructive changes;
- corrupted storage or failed infrastructure.

## Trust boundaries

The following must be treated as separate failure domains where practical:

1. developer workstation;
2. source-control account/provider;
3. CI runners;
4. backup encryption material;
5. off-site recovery provider A;
6. off-site recovery provider B;
7. signing authority;
8. production infrastructure;
9. database/state providers;
10. console/platform-holder environments;
11. AI/automation systems;
12. generated products and untrusted project content.

No one boundary should possess enough authority to silently rewrite source, destroy all backups, replace trusted artifacts, and restore signing authority.

## Primary threats

### Source and CI compromise

Threats:
- direct malicious push;
- compromised token;
- workflow modification;
- floating action tag takeover;
- poisoned build step.

Controls:
- PR verification;
- immutable action pins;
- CodeQL/static analysis;
- CODEOWNERS ownership intent;
- branch-protection requirement tracked by repository governance;
- exact-SHA recovery;
- independent recovery copies.

### Build and artifact compromise

Threats:
- compiler/toolchain compromise;
- artifact substitution;
- stale or mismatched build;
- dependency registry compromise.

Controls:
- source SHA in artifact evidence;
- cryptographic digests;
- known-good artifact retention;
- dependency register;
- future SBOM/attestation;
- rebuild/restore verification.

### Secret and trust compromise

Threats:
- committed credentials;
- leaked backup keys;
- signing-key theft;
- console credential exposure.

Controls:
- secret-name-only inventory;
- credential rotation procedures;
- no private keys in repository recovery;
- independent signing/trust recovery;
- automated obvious-secret pattern checks.

### Destructive recovery attack

Threats:
- attacker deletes repository and backups;
- attacker replaces recovery objects;
- attacker compromises GitHub and Actions together.

Controls:
- two independent off-site targets;
- object versioning/immutability requirements;
- backup-writer credentials without delete/admin capability;
- encrypted/authenticated recovery objects;
- retrieval and restore proof;
- independent alert hook.

### Future data loss

Threats:
- database corruption;
- destructive migration;
- storage deletion;
- queue loss/replay duplication.

Controls:
- PITR/equivalent continuous recovery required before production dependence;
- schema/migration identity;
- isolated restore drills;
- versioned/immutable object storage;
- replay/idempotency requirements.

### Untrusted engine/project input

Future engines must assume assets, network packets, save files, mods, plugins, shaders, scripts, generated AppForge projects and UGC can be hostile.

Required direction:
- strict parsing and bounds checks;
- capability-limited plugins;
- sandboxing/isolation where appropriate;
- fuzzing for parsers and network-facing formats;
- authenticated update/package channels;
- least privilege;
- explicit trust classification of external content.

## Security completion rule

A control is not considered complete because a document says it exists. It requires executable verification or external provider evidence appropriate to that control.
