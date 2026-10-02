# TrillionEngine Certified Partner Program

## Purpose

The TrillionEngine Certified Partner Program is the long-term framework for technology and commercial partners whose products integrate with TrillionEngine.

Certification exists to create trust without surrendering control of the engine.

## Core promise

A Certified Partner integration has been evaluated for an explicitly recorded scope and version against TrillionEngine requirements for:

- technical compatibility;
- security boundaries;
- provenance and package identity;
- vulnerability handling;
- license/commercial suitability;
- supported platforms;
- update and rollback behavior;
- replacement/revocation behavior;
- support ownership;
- documentation and developer experience.

Certification does **not** grant access to TrillionAi owner credentials, signing authority, recovery systems, payment credentials, repository administration or unrestricted engine internals.

## Program states

`applicant → provisional → certified → suspended/revoked/expired`

A partner can return from suspension after remediation and re-verification.

## Certification scope

Certification is versioned and scoped. A company is not globally certified merely because one adapter passed review.

A certification record identifies:
- partner legal entity;
- adapter/product;
- exact versions;
- supported TrillionEngine API versions;
- supported target platforms;
- permitted capabilities;
- certification issue/expiry;
- security contact;
- technical contact;
- evidence references.

## Technical requirements

A certified executable adapter must:

1. use the public/versioned TrillionEngine adapter boundary;
2. avoid direct dependency on private engine internals;
3. use out-of-process sandbox execution by default;
4. declare requested capabilities;
5. provide package signatures and provenance;
6. provide an SBOM;
7. pass applicable vulnerability/security checks;
8. pass compatibility tests;
9. support clean shutdown/error handling;
10. provide a revocation/replacement identifier.

## Security response

Partners must maintain a security contact and vulnerability-response process.

Critical issues may result in immediate package quarantine or revocation.

For non-critical contractual, support or commercial issues, TrillionAi should prefer controlled deprecation and migration where security permits, avoiding unnecessary disruption for developers or players.

## Commercial opportunities

The program is designed to support future models including:

- verified marketplace distribution;
- premium integrations;
- certification fees;
- enterprise support;
- co-marketing;
- referrals;
- revenue sharing;
- commercial middleware bundles;
- partner-specific service plans.

No revenue model is assumed by certification itself; commercial terms are separate agreements.

## Independence

Every partner integration must retain a replacement path.

The engine must remain capable of substituting another adapter/provider without requiring a redesign of core engine systems.

## Future projects

These partner/security principles should apply consistently to future TrillionAi projects that consume TrillionEngine or its SDK. Project-specific exceptions must be explicit rather than silently weakening the engine-wide boundary.
