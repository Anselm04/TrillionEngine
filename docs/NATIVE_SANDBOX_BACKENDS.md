# Trillion Native Sandbox Backends

The Trillion Isolation Security Layer has one platform-neutral policy and three native enforcement backends:

- Windows
- Linux
- macOS

The engine-facing contract stays the same. Native backends may advertise only controls they actually implement. The Workload Supervisor remains fail-closed: if the requested isolation profile requires a control the selected backend does not provide, the workload is rejected before launch.

## Windows backend

Current native controls:

- separate process/address-space boundary;
- scrubbed environment with no inherited secret environment;
- Windows Job Object containment;
- one-process job limit to block child-process trees;
- process/job memory ceiling;
- process CPU-time ceiling;
- kill-on-job-close crash/owner containment;
- explicit workload lifecycle for termination/restart.

The Windows backend does **not** currently claim deny-by-default filesystem or network isolation. Those require a stronger token/AppContainer-style boundary before they can honestly be advertised.

## Linux backend

Current native controls:

- separate process/address-space boundary;
- scrubbed environment with no inherited secret environment;
- RLIMIT memory and CPU ceilings;
- `PR_SET_DUMPABLE=0`;
- `PR_SET_NO_NEW_PRIVS`;
- seccomp filter denying process creation and ptrace;
- process-group containment and explicit lifecycle.

The Linux backend does **not** yet claim deny-by-default filesystem or network isolation. Those will be added through a verified filesystem allowlist and network namespace/filter backend rather than being marked green prematurely.

## macOS backend

Current native controls:

- separate process/address-space boundary;
- scrubbed environment with no inherited secret environment;
- RLIMIT memory and CPU ceilings;
- native no-network sandbox profile;
- process-group containment and explicit lifecycle.

The macOS backend currently claims native network denial but does **not** claim deny-by-default filesystem isolation or child-process restriction.

## Why capabilities differ

Windows, Linux and macOS expose different primitives. TrillionEngine therefore defines the required security properties once and maps them to platform-native mechanisms.

This avoids two dangerous failure modes:

1. pretending an OS provides a control that has not actually been wired; and
2. weakening the Pit Bull profile merely to obtain a green status.

The intended progression is:

```text
shared isolation policy
        ↓
native capability assessment
        ↓
OS-native enforcement
        ↓
workload launch only when requirements are satisfied
```

A future capability-broker/IPC layer will provide the shared IPC validation, message-size limits, rate limits and audit controls required by the full Pit Bull profile.
