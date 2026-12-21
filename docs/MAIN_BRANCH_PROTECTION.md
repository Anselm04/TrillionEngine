# Main Branch Protection

TrillionEngine treats the GitHub `main` branch as an integration security boundary, not a production release qualification.

The required configuration is defined in:

`security/main-branch-protection.json`

The application helper is:

`scripts/apply-main-branch-protection.sh`

## Required behavior

The protected branch must:

- require pull requests before updating `main`;
- require the Linux native regression and sanitizer checks;
- require the Security Baseline jobs;
- require CodeQL;
- require Recovery Readiness;
- require branches to be current with `main` before merge;
- apply the rules to repository administrators;
- require linear history;
- require resolved review conversations;
- deny force pushes;
- deny branch deletion.

## Engineering and release qualification

Owner-approved change, 2026-12-22: eight essential checks are mandatory before merge:

- Native test / Linux x86-64
- Sanitizers / Linux x86-64
- Source security and policy validation
- Hardened Linux build
- Clang static analysis
- CodeQL / C++
- Validate recovery foundation
- Security posture invariants

The other nine platform checks remain in Engine CI: they continue running on pull requests and on main; they are not individual mandatory branch protection contexts. Failures must be recorded and resolved before a release. A platform failure affecting security or the change being integrated must not be treated as an irrelevant failure.

All 17 original checks are retained in the machine-readable `release_qualification.required_contexts` inventory. Every check must succeed on the exact release candidate; missing, skipped, cancelled or failed evidence blocks release qualification. This is a qualification requirement, not evidence that automated publishing or production release enforcement has been configured. Do not deploy or release merely because main integration is green.

The existing security, isolation, recovery and supply-chain controls remain unchanged. The scheduled governance monitor continues to fail on missing protection; an existing open remediation issue is reused without duplicate daily comments.

## Solo-owner review rule

The repository currently uses zero mandatory human approvals.

This is intentional: the pull-request path and essential automated security gates remain mandatory, but a one-owner repository is not locked waiting for a second human reviewer that does not exist.

When a trusted second maintainer or security reviewer is established, the approval count can be increased without changing the rest of the protection architecture.

## Checks deliberately not required for PR merge

Post-merge recovery jobs and repository-governance monitoring are not required PR status checks because they do not all execute on pull requests.

A status check must run on every pull request before it can safely be made mandatory. Otherwise GitHub can leave a valid pull request permanently waiting for a check that will never be created.

## Administrative authority

Branch protection is a GitHub repository-administration setting. Source code cannot simulate it.

The repository governance workflow must remain red while GitHub reports `main` as unprotected.

The protection script requires an authenticated GitHub identity with repository `Administration: write` permission. It verifies the resulting configuration after applying it.
