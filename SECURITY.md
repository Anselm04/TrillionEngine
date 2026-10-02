# TrillionEngine Security Policy

## Security standard

Security issues are treated as engineering defects and recovery risks. TrillionEngine must fail closed where a security boundary is uncertain and must not claim a control is active without verification evidence.

## Reporting a vulnerability

Do not publish exploit details, credentials, private keys, tokens, proprietary console material, or sensitive recovery information in a public issue.

Use GitHub's private vulnerability-reporting / Security Advisory path for this repository when available. If that path is unavailable, contact the repository owner through a private channel before publishing technical details.

Include:

- affected commit or release;
- affected platform/architecture;
- reproducible behavior;
- security impact;
- minimum reproduction steps;
- any known workaround;
- whether credentials, signing authority, data, or recovery systems may be affected.

## Critical classes

Treat the following as critical until assessed:

- remote code execution;
- arbitrary code execution during build or asset processing;
- supply-chain or CI compromise;
- credential or signing-key exposure;
- sandbox escape;
- privilege escalation;
- malicious plugin/module execution;
- unsafe deserialization or untrusted asset parsing;
- repository/recovery corruption;
- tampering with build artifacts or provenance;
- vulnerabilities affecting future networking, multiplayer, commerce, anti-cheat, cloud, console, AppForge, or RideGlobal integrations.

## Response rules

1. Preserve evidence.
2. Do not trust the newest revision merely because it is newest.
3. Stop affected publishing/deployment/signing paths when compromise is credible.
4. Select a known-good revision using independent evidence.
5. Rotate credentials or trust material where exposure is possible.
6. Fix through a reviewed branch/PR.
7. Run CI, sanitizers, static/security analysis, recovery-readiness checks, and relevant platform verification.
8. Rebuild affected artifacts from a trusted source state.
9. Record recovery and remediation evidence.
10. Add regression coverage where practical.

## Secret handling

Never commit:

- passwords;
- API tokens;
- private keys;
- backup decryption material;
- recovery codes;
- cloud owner credentials;
- console platform credentials or prohibited SDK material;
- signing private keys.

The repository may store secret **names**, ownership/recovery metadata, and rotation procedures, but never secret values.

## AI and automation

AI systems and automated tooling are change producers, not trust authorities. They must not be the sole authority for security-sensitive promotion, key recovery, owner-account recovery, signing restoration, or selection of a post-compromise recovery point.

## Supported state

Until TrillionEngine reaches a formal stable release, security fixes apply to the active development line unless a release-specific support policy explicitly states otherwise.
