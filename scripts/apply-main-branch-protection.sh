#!/usr/bin/env bash
set -euo pipefail

repo="${TRILLION_REPOSITORY:-Anselm04/TrillionEngine}"
branch="${TRILLION_PROTECTED_BRANCH:-main}"
policy_file="${TRILLION_BRANCH_PROTECTION_POLICY:-security/main-branch-protection.json}"

if ! command -v gh >/dev/null 2>&1; then
  echo "GitHub CLI (gh) is required." >&2
  exit 2
fi

if [ ! -f "$policy_file" ]; then
  echo "Protection policy not found: $policy_file" >&2
  exit 2
fi

python3 - "$policy_file" >/tmp/trillion-main-protection.json <<'PY'
import json
import sys

policy = json.load(open(sys.argv[1], encoding="utf-8"))
checks = [
    {
        "context": context,
        "app_id": policy["required_status_checks"]["github_actions_app_id"],
    }
    for context in policy["required_status_checks"]["contexts"]
]

payload = {
    "required_status_checks": {
        "strict": policy["required_status_checks"]["strict"],
        "checks": checks,
    },
    "enforce_admins": policy["enforce_admins"],
    "required_pull_request_reviews": {
        "dismiss_stale_reviews": policy["pull_request"]["dismiss_stale_reviews"],
        "require_code_owner_reviews": policy["pull_request"]["require_code_owner_reviews"],
        "required_approving_review_count": policy["pull_request"]["required_approving_review_count"],
        "require_last_push_approval": policy["pull_request"]["require_last_push_approval"],
    },
    "restrictions": policy["restrictions"],
    "required_linear_history": policy["required_linear_history"],
    "allow_force_pushes": policy["allow_force_pushes"],
    "allow_deletions": policy["allow_deletions"],
    "block_creations": False,
    "required_conversation_resolution": policy["required_conversation_resolution"],
    "lock_branch": policy["lock_branch"],
    "allow_fork_syncing": policy["allow_fork_syncing"],
}

json.dump(payload, sys.stdout, indent=2)
sys.stdout.write("\n")
PY

echo "Applying TrillionEngine protection to $repo:$branch"
gh api   --method PUT   -H "Accept: application/vnd.github+json"   -H "X-GitHub-Api-Version: 2026-03-10"   "repos/$repo/branches/$branch/protection"   --input /tmp/trillion-main-protection.json >/tmp/trillion-main-protection-response.json

echo "Verifying protection..."
gh api   -H "Accept: application/vnd.github+json"   -H "X-GitHub-Api-Version: 2026-03-10"   "repos/$repo/branches/$branch/protection"   >/tmp/trillion-main-protection-verified.json

python3 - "$policy_file" /tmp/trillion-main-protection-verified.json <<'PY'
import json
import sys

policy = json.load(open(sys.argv[1], encoding="utf-8"))
actual = json.load(open(sys.argv[2], encoding="utf-8"))

required = set(policy["required_status_checks"]["contexts"])
actual_checks = {
    item["context"]
    for item in actual["required_status_checks"].get("checks", [])
}
if not actual_checks:
    actual_checks = set(actual["required_status_checks"].get("contexts", []))

missing = sorted(required - actual_checks)
assert not missing, f"missing required status checks: {missing}"
assert actual["required_status_checks"]["strict"] is True
assert actual["enforce_admins"]["enabled"] is True
assert actual["required_pull_request_reviews"]["required_approving_review_count"] == 0
assert actual["required_linear_history"]["enabled"] is True
assert actual["required_conversation_resolution"]["enabled"] is True
assert actual["allow_force_pushes"]["enabled"] is False
assert actual["allow_deletions"]["enabled"] is False

print("TrillionEngine main protection verified.")
PY
