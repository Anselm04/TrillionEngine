# TrillionEngine Total-Loss Recovery Runbook

## Trigger

Use this runbook when the primary repository, primary workstation, cloud environment, build farm, deployment system, or owner session is unavailable or cannot be trusted.

Examples include destructive malware, ransomware, repository deletion, compromised AI automation, supply-chain compromise, credential theft, malicious commits, provider failure or complete infrastructure loss.

## Phase 1 — Contain

1. Stop automated release, deployment, package publication and signing.
2. Revoke or suspend suspicious automation credentials where possible.
3. Preserve incident evidence.
4. Do not trust the current `main` branch solely because it is current.
5. Move recovery work to a clean device/environment.

## Phase 2 — Establish owner trust

Recover owner control independently of the failed system.

Verify:

- source-control owner access;
- primary email recovery;
- MFA/passkey/hardware-key recovery;
- domain/registrar ownership;
- backup storage access;
- future deployment provider ownership;
- future database/storage ownership;
- future commerce/payment ownership;
- future signing/certification authority.

Do not store raw secret values in this repository.

## Phase 3 — Select recovery point

Choose the newest revision supported by independent evidence:

- known commit SHA;
- completed recovery package;
- valid checksum manifest;
- successful clean restore;
- successful build/tests;
- any applicable release/certification evidence.

## Phase 4 — Restore source

1. Retrieve a verified recovery package from an independent storage location.
2. Verify the encrypted object checksum before decryption.
3. Decrypt using separately retained recovery material.
4. Verify all package checksums.
5. Verify the Git bundle.
6. Restore into a new empty directory.
7. Run `git fsck --full --strict`.
8. Confirm restored HEAD equals the selected recovery SHA.

## Phase 5 — Rebuild engine

From the restored repository:

```bash
cmake -S . -B build -DTRILLION_BUILD_TESTS=ON
cmake --build build --config Release --parallel
ctest --test-dir build -C Release --output-on-failure
```

Then run the sanitizer configuration or equivalent memory/undefined-behavior verification supported by the recovery environment.

No source recovery is considered complete until the restored code builds and tests from the clean environment.

## Phase 6 — Restore connected recovery classes

Use `recovery/recovery-contract.json` as the inventory.

For each connected dependency:

1. identify the provider-specific adapter/runbook;
2. restore or recreate configuration;
3. restore state or rebuild it according to its declared recovery mode;
4. rotate compromised credentials;
5. verify integrity;
6. reconnect it to the engine/toolchain;
7. record measured RPO/RTO.

Do not skip classes because they are inconvenient or were added later.

## Phase 7 — Re-establish production authority

Only after all applicable recovery classes have passed verification:

- restore signing authority;
- restore package publication;
- restore deployment authority;
- reconnect production services;
- restore DNS/domain routing;
- resume commerce or entitlement processing;
- resume automated agents.

## Phase 8 — Verify and promote

Verify the exact recovered revision and connected infrastructure.

Promotion requires:

- source integrity;
- successful clean build;
- successful automated tests;
- sanitizer/security verification;
- artifact identity;
- required service health;
- required state integrity;
- documented credential rotation where compromise was possible.

## Phase 9 — Post-recovery

Record:

- incident start;
- chosen recovery point;
- recovery package identity;
- measured repository restore time;
- measured full-system recovery time;
- lost data window, if any;
- rotated credentials;
- failed assumptions;
- new dependencies discovered during recovery.

Update recovery adapters and drills based on evidence from the incident.

## Hard rule

A recovery path that has never been restored and verified is an assumption, not a backup.
