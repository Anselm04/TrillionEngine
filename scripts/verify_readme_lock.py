#!/usr/bin/env python3
import hashlib
import json
import sys
from pathlib import Path

root = Path(sys.argv[1] if len(sys.argv) > 1 else ".").resolve()
policy_path = root / "security/readme-lock.json"
policy = json.loads(policy_path.read_text(encoding="utf-8"))

target = root / policy["file"]
data = target.read_bytes()
blob = b"blob " + str(len(data)).encode("ascii") + b"\0" + data
actual = hashlib.sha1(blob).hexdigest()
expected = policy["approved_git_blob_sha"]

if actual != expected:
    raise SystemExit(
        f"README lock violation: {policy['file']} changed without an approved lock update. "
        f"Expected Git blob {expected}, got {actual}."
    )

print(f"README lock verified: {actual}")
