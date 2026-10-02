# TrillionEngine Third-Party Boundary

This directory is the controlled landing zone for approved third-party implementation material.

Third-party code does **not** become part of the trusted engine core merely because it is stored in this repository.

## Permanent rules

1. Third-party integrations connect through TrillionEngine-owned interfaces and adapters.
2. Third-party code must not be included directly by `engine/core/` or other trusted core implementation.
3. Untrusted/community/partner executable code defaults to out-of-process sandbox execution.
4. In-process native execution requires an explicit trusted exception and additional review.
5. Signing authority, owner identity, recovery controls, repository administration, payment credentials, secret stores, raw host-process memory and arbitrary host execution are never directly grantable.
6. Every executable package requires identity, version, digest, signature/provenance evidence, SBOM evidence, vulnerability-scan evidence and license/commercial approval before activation.
7. Revocation must be possible by adapter identity, package digest or revocation identifier.
8. A revoked or quarantined integration must be replaceable without redesigning the engine.
9. Proprietary console/platform material remains subject to platform-holder licensing and storage rules.
10. Third-party dependencies are recorded in the machine-readable dependency register and applicable notices before production adoption.

## Repository classes

- `open_source/` — approved redistributable open-source components or adapters.
- `commercial/` — licensed commercial middleware/integrations.
- `platform/` — restricted platform integrations subject to platform-holder agreements.
- `partner/` — TrillionEngine Certified Partner integration material.

External SaaS services do not need their SDK source copied here. They may remain behind adapters while their provider/recovery/security metadata is tracked elsewhere.
