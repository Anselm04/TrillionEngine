# Platform Certification Matrix

TrillionEngine treats every platform family as a first-class target. Architecture readiness, compilation, real-device execution, hardware validation, and platform-holder certification are separate gates.

## Native runtime-tested
- Linux x86-64
- Windows x86-64
- macOS native runner architecture

## Public-toolchain cross-compiled
- Linux ARM64
- Linux RISC-V64
- Android ARM64
- Android x86-64
- WebAssembly
- Windows ARM64
- iOS/iPadOS ARM64

## Device-class contracts
Core Runtime represents phones, tablets, laptops/Chromebooks, gaming handhelds, XR devices, cloud instances, browsers, headless servers, and consoles.

## Restricted console families
First-class target identities and adapter sockets are reserved for:
- Sony PlayStation
- Microsoft Xbox
- Nintendo consoles
- future/restricted consoles through stable custom platform IDs

These require official developer-program access, licensed SDK/toolchains, and permitted hardware before compile/runtime certification can truthfully be marked green.

## Certification states
- Architecture-ready
- Cross-compile green
- Native/runtime green
- Hardware green
- Platform-certified

No target may skip a required state or be marked green from representation alone.
