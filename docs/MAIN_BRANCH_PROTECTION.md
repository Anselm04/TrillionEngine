# Main Branch Protection

TrillionEngine treats the GitHub `main` branch as a production security boundary.

The required configuration is defined in:

`security/main-branch-protection.json`

The application helper is:

`scripts/apply-main-branch-protection.sh`

## Required behavior

The protected branch must:

- require pull requests before updating `main`;
- require the complete Engine CI matrix;
- require the Security Baseline jobs;
- require CodeQL;
- require Recovery Readiness;
- require branches to be current with `main` before merge;
- apply the rules to repository administrators;
- require linear history;
- require resolved review conversations;
- deny force pushes;
- deny branch deletion.

## Solo-owner review rule

The repository currently uses zero mandatory human approvals.

This is intentional: the pull-request path and all automated security gates remain mandatory, but a one-owner repository is not locked waiting for a second human reviewer that does not exist.

When a trusted second maintainer or security reviewer is established, the approval count can be increased without changing the rest of the protection architecture.

## Checks deliberately not required for PR merge

Post-merge recovery jobs and repository-governance monitoring are not required PR status checks because they do not all execute on pull requests.

A status check must run on every pull request before it can safely be made mandatory. Otherwise GitHub can leave a valid pull request permanently waiting for a check that will never be created.

## Administrative authority

Branch protection is a GitHub repository-administration setting. Source code cannot simulate it.

The repository governance workflow must remain red while GitHub reports `main` as unprotected.

The protection script requires an authenticated GitHub identity with repository `Administration: write` permission. It verifies the resulting configuration after applying it.
