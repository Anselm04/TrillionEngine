# TrillionEngine Roadmap

## v0.1 — Core bootstrap ✅
- C++20 core library
- module lifecycle and registry
- fixed-step engine loop
- sandbox application
- automated core tests
- continuous integration

## v0.2 — Platform foundation 🚧
Implemented:
- monotonic engine clock
- engine-owned input state
- window interface
- headless window backend for tests and dedicated servers
- platform tests
- API version, error/result and strong-ID foundation contracts
- lifecycle and capability contracts
- native target detection and platform target representation
- device-adaptive runtime profile contracts
- Xbox, PlayStation and Nintendo restricted-console adapter sockets
- native CI testing on Linux x86-64, Windows x86-64 and macOS
- public-toolchain cross-compilation for Linux ARM64, Linux RISC-V64, Android ARM64/x86-64, WebAssembly, Windows ARM64 and iOS/iPadOS ARM64
- Release-safe test checks and Linux ASan/UBSan verification

Next:
- Windows native window
- Linux native window
- macOS native window
- keyboard/mouse/gamepad native event translation
- threading primitives
- filesystem and diagnostics

## v0.3 — Renderer foundation
- rendering hardware interface
- Vulkan-first backend
- GPU resource lifetime model
- shader pipeline
- mesh and texture resources
- physically based material foundation
- camera and lighting

## v0.4 — Game-world foundation
- entities/components
- scenes
- transforms
- cameras
- asset registry
- serialization

## v0.5 — Physics and animation
- rigid-body abstraction
- collision system
- vehicle hooks
- skeletal animation
- blending
- inverse kinematics

## v0.6 — Audio and UI
- spatial audio
- mixer
- UI runtime
- accessibility hooks

## v0.7 — Networking
- transport abstraction
- authoritative simulation
- client prediction
- interpolation
- replay framework
- multiplayer session hooks

## v0.8 — World streaming
- terrain
- streaming cells
- LOD and culling
- vegetation
- weather hooks
- large-world coordinate strategy

## v0.9 — Editor and SDK
- scene editor
- asset browser
- material tools
- profiler
- stable game SDK
- command-line project/build tooling

## v1.0 — Production engine
- RideGlobal vertical slice shipped on TrillionEngine
- production build/package pipeline
- crash diagnostics and profiling
- versioned SDK contract
- AppForge adapter contract
