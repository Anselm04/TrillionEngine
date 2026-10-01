# TrillionEngine Portability Foundation

TrillionEngine must not assume that a game runs on one operating system, CPU family, form factor, graphics backend, input model, or execution environment.

The Core Runtime owns only the neutral identity and compatibility contracts. Platform-specific implementation belongs in the Platform domain and later specialist domains.

## Target families reserved from the beginning

- Windows
- Linux
- macOS
- iOS
- iPadOS
- Android
- ChromeOS
- Web / WebAssembly
- tvOS
- visionOS
- FreeBSD-class Unix targets
- licensed console targets
- desktop PCs
- laptops
- phones
- tablets
- gaming handhelds
- consoles
- XR devices
- dedicated/headless servers
- cloud instances
- browser runtimes
- embedded/special-purpose devices
- future/custom platforms

CPU architecture identity currently reserves x86, x86-64, ARM32, ARM64, WASM32, WASM64, RISC-V 64 and a custom/future architecture path.

## Permanent portability rules

1. Core Runtime contains no OS-specific implementation.
2. Shared engine code must not assume one CPU architecture, pointer size, or endian layout.
3. Platform-specific behavior is provided through versioned TrillionEngine-owned interfaces.
4. Device form factor is separate from operating system.
5. Execution environment is separate from both device and operating system.
6. Unknown future platforms and architectures must have a stable custom identifier rather than requiring a rewrite of Core.
7. Graphics, audio, input, networking, storage, sensors and other device capabilities are implemented by their owning domains and exposed through capability negotiation.
8. A target is not considered supported merely because it is represented by the foundation. Real support requires a toolchain build, runtime tests on appropriate hardware/emulators/simulators, and domain-specific certification.

## Verification layers

The current CI proves native desktop portability on Linux, Windows and macOS. Mobile, Web, ChromeOS, handheld, console, XR and other targets will gain their own toolchain and hardware/runtime verification gates as those platform backends are implemented.
