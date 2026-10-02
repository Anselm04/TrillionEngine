#!/usr/bin/env python3
import runpy

namespace = runpy.run_path("scripts/verify_security_posture.py")
pattern = namespace["action_ref"]

embedded = r'''
      - name: Verify workflow supply-chain pins
        run: |
          python3 - <<'PY'
          action_ref = re.compile(r"uses:\s*([^\s#]+)")
          PY
'''
assert list(pattern.finditer(embedded)) == [], "embedded script text must not be parsed as YAML uses keys"

valid = """
      - name: Checkout
        uses: actions/checkout@11d5960a326750d5838078e36cf38b85af677262
"""
matches = [m.group(1) for m in pattern.finditer(valid)]
assert matches == ["actions/checkout@11d5960a326750d5838078e36cf38b85af677262"]

unpinned = """
      - name: Checkout
        uses: actions/checkout@v7
"""
matches = [m.group(1) for m in pattern.finditer(unpinned)]
assert matches == ["actions/checkout@v7"]

print("security posture action parser regression tests passed")
