# Universal Filesystem Isolation

TrillionEngine applies one filesystem security rule across device classes:

**Filesystem access is denied unless an explicit Trillion policy grants it.**

This rule is not limited to plugins. It applies to engine-owned filesystem operations, generated projects, tools, asset processors, third-party workloads, cloud workers and future device/platform adapters.

## Two enforcement layers

### 1. Trillion Filesystem Broker

The broker is platform-neutral and is compiled into the Trillion isolation-security library.

It:
- denies access by default;
- grants access only beneath explicitly registered roots;
- distinguishes read, write, create and remove authority;
- normalizes paths before policy evaluation;
- rejects traversal outside an approved root;
- resolves existing symlink ancestors before authorization;
- keeps credential, signing and recovery locations outside implicit grants.

Engine subsystems that need filesystem access should use this broker rather than inventing their own allowlists.

### 2. Device/OS containment

The broker is not treated as a substitute for an OS security boundary when hostile native code can execute.

Current model:

| Platform/device family | Boundary |
| --- | --- |
| Windows | AppContainer/native process sandbox + Trillion broker |
| Linux | Landlock/native process sandbox + Trillion broker |
| macOS | native sandbox profile + Trillion broker |
| Android | Android application sandbox/scoped-storage boundary + Trillion broker |
| iPhone/iPad | Apple application container + Trillion broker |
| tvOS/visionOS | Apple platform application container + Trillion broker |
| Browser/WebAssembly | browser origin/runtime sandbox + Trillion broker |
| ChromeOS | active Linux/Android/browser host sandbox + Trillion broker |
| Gaming handhelds | underlying supported OS backend + Trillion broker |
| Server/cloud | native/container/VM boundary + Trillion broker |
| Consoles | platform-holder sandbox + Trillion broker |
| Embedded/custom | Trillion broker + separately verified host isolation |

## Evidence levels

A target is not called runtime-secure simply because code compiles.

- **runtime-verified**: behavioral isolation has run on the target OS.
- **toolchain-compiled**: the shared policy/broker builds for that target, but device execution has not yet been demonstrated.
- **architecture-reserved**: the boundary is defined but requires a future host/SDK implementation.
- **restricted-sdk-required**: console enforcement requires the relevant platform-holder SDK and legal access.

## Mobile threat model

Mobile devices are treated as capable computers, not as inherently safe clients.

A compromised or malicious mobile workload must not receive:
- unrestricted project storage;
- engine source;
- signing material;
- recovery material;
- owner credentials;
- unrelated application data.

On mobile platforms, Trillion uses the OS application sandbox as the outer boundary and the Trillion Filesystem Broker as the inner least-privilege boundary.

## Fail-closed rule

If a workload requires hostile-code isolation and the platform cannot demonstrate an appropriate host boundary, it must not be promoted to a trusted execution state.

Restricted platforms are never marked verified based solely on a public scaffold or cross-compile result.
