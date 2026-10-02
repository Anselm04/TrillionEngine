#!/usr/bin/env python3
import json
import sys
from pathlib import Path

ROOT = Path(sys.argv[1] if len(sys.argv) > 1 else ".").resolve()
policy = json.loads((ROOT / "security/first-party-source-policy.json").read_text(encoding="utf-8"))
deps = json.loads((ROOT / "security/dependency-register.json").read_text(encoding="utf-8"))

assert policy["policy"] == "first-party-source-only"
assert deps["runtime_dependencies"] == []
assert deps.get("vendored_dependencies", []) == []

for key, value in policy["rules"].items():
    if key.endswith("_forbidden") or key.endswith("_required"):
        assert value is True, f"first-party source rule weakened: {key}"

forbidden_tokens = tuple(policy["forbidden_repository_patterns"])
scan_suffixes = {
    ".cmake", ".txt", ".json", ".yaml", ".yml", ".toml",
    ".py", ".sh", ".ps1", ".bat", ".cpp", ".cc", ".cxx", ".c", ".hpp", ".h"
}
exclude_roots = {".git", "build", "build-debug", "build-release"}

violations = []
for path in ROOT.rglob("*"):
    if not path.is_file():
        continue
    rel = path.relative_to(ROOT)
    if rel.parts and rel.parts[0] in exclude_roots:
        continue
    if path.suffix.lower() not in scan_suffixes and path.name not in {"CMakeLists.txt"}:
        continue
    try:
        content = path.read_text(encoding="utf-8", errors="ignore")
    except OSError:
        continue
    for token in forbidden_tokens:
        # Policy and verifier contain the token names intentionally.
        if rel.as_posix() in {
            "security/first-party-source-policy.json",
            "scripts/verify_first_party_source.py",
        }:
            continue
        if token in content or rel.name == token:
            violations.append(f"{rel}: forbidden external dependency mechanism '{token}'")

for root_name in ("vendor", "vendors", "node_modules"):
    for path in ROOT.rglob(root_name):
        if path.is_dir():
            violations.append(f"{path.relative_to(ROOT)}: vendored dependency directory forbidden")

if violations:
    raise SystemExit(
        "First-party source policy violations detected:\n" + "\n".join(sorted(set(violations)))
    )

print("TrillionEngine first-party source policy verified.")
