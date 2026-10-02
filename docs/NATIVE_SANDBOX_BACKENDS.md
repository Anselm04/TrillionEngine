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

The Windows backend now enforces deny-by-default filesystem isolation with an AppContainer security boundary. The workload receives explicit access only to its sandbox root, its executable, and any engine-approved read-only paths. Temporary ACL grants are restored when the workload is terminated. Network access is still not advertised by this backend until its network policy is independently verified.

## Linux backend

Current native controls:

- separate process/address-space boundary;
- scrubbed environment with no inherited secret environment;
- RLIMIT memory and CPU ceilings;
- `PR_SET_DUMPABLE=0`;
- `PR_SET_NO_NEW_PRIVS`;
- seccomp filter denying process creation and ptrace;
- process-group containment and explicit lifecycle.

The Linux backend now enforces deny-by-default filesystem isolation with Landlock. The workload receives read/execute access only to required runtime locations and its executable, plus full access to its sandbox root and explicitly approved read-only paths. The backend advertises this capability only when the running kernel reports Landlock support. Network isolation is still not advertised until the separate network backend is implemented and verified.

## macOS backend

Current native controls:

- separate process/address-space boundary;
- scrubbed environment with no inherited secret environment;
- RLIMIT memory and CPU ceilings;
- native no-network sandbox profile;
- process-group containment and explicit lifecycle.

The macOS backend now uses a custom native sandbox profile with `(deny default)`, explicitly allows only required system/runtime reads, the workload executable, approved read-only paths, and read/write access to the sandbox root. Network access remains denied by the same profile. Child-process restriction is still not claimed until separately enforced.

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


## Filesystem escape verification

The native backend test suite launches a real probe process inside each desktop sandbox. The probe is given a writable sandbox directory and a file immediately outside that directory.

A backend passes only when:

- the probe can execute and write its result inside the sandbox root;
- reading the sibling forbidden file is denied;
- creating a sibling file outside the sandbox root is denied;
- the parent process's test secret environment variable is not inherited.

A backend does not receive the `FilesystemDenyByDefault` capability merely because policy documentation exists; the native implementation and escape test must pass on that operating system.


## Behavioral filesystem proof

Native CI does not accept capability advertising by itself. The Windows, Linux and macOS native test jobs launch a real sandboxed probe executable.

The probe must:

1. successfully write inside its assigned sandbox root;
2. fail to read a deliberately created sibling file outside the sandbox root; and
3. write a proof file inside the root only after the outside read is denied.

A backend is not considered filesystem-isolated when this behavioral test fails.


## macOS memory-quota truthfulness

macOS does not provide the same usable `RLIMIT_AS` hard address-space quota available on Linux. The macOS backend therefore does not advertise `MemoryQuota` merely because a symbolic resource constant exists.

CPU limiting remains native. A future supervisor-backed macOS memory limiter must be behaviorally verified before `MemoryQuota` can be advertised. Until then, a policy that requires a hard memory quota fails closed on macOS.
