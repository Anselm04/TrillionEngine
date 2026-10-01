# Platform Certification Matrix

A green status must identify what has actually been proven.

## Runtime-tested on GitHub-hosted machines

- Linux x86-64
- Windows x86-64
- macOS native runner architecture

These gates compile, link and run the automated test suite.

## Cross-compiled/toolchain-verified

- Linux ARM64
- Linux RISC-V64
- Android ARM64
- Android x86-64
- WebAssembly
- Windows ARM64
- iOS/iPadOS ARM64

These gates prove that the current source can be compiled and linked for the target toolchain. They do not claim physical-device runtime certification.

## Device-class compatibility contracts

Core Runtime tests explicitly represent phones, tablets, laptops/Chromebooks, gaming handhelds, XR devices, cloud instances, browsers and headless servers.

A device class is not a separate compiler platform. For example, iPhone and iPad share the Apple mobile toolchain, while Chromebooks may execute ChromeOS-native, Android, Linux-container or Web workloads.

## Not yet certifiable with public CI alone

- PlayStation
- Xbox
- Nintendo platforms
- other restricted/licensed consoles
- proprietary future hardware

These require licensed SDKs, agreements and/or hardware. They must never be marked supported merely because the Core Runtime can represent them.

## Meaning of green

- **Native green:** built and tests executed on that platform runner.
- **Cross-compile green:** built successfully with that target toolchain.
- **Hardware-certified green:** reserved for later real-device/emulator/simulator test suites with defined acceptance criteria.

Representation, compilation and hardware certification are intentionally separate.
