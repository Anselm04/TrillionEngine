# TrillionEngine

**TrillionEngine** is an independent, reusable, high-performance game-engine platform developed from the ground up in modern C++ for TrillionAi games and future third-party projects.

RideGlobal is planned as the first production game to integrate with TrillionEngine through a stable game-facing SDK/harness. AppForge will integrate later through a separate adapter rather than becoming coupled to engine internals.

## Current status

**v0.2.0-dev — platform foundation in progress**

Completed so far:

- C++20 core library
- Engine lifecycle
- Modular subsystem interface and registry
- Deterministic fixed-step update loop
- Runnable sandbox executable
- Core automated tests
- Cross-platform CMake foundation
- GitHub Actions CI on Linux, Windows and macOS
- Monotonic engine clock
- Engine-owned input state
- Window abstraction
- Headless window backend for dedicated servers and automated tests
- Platform automated tests
- Clean-room/legal engineering policy
- Third-party dependency register

No third-party runtime libraries are required by the current engine foundation.

## Architecture

```text
TrillionEngine
├── engine/
│   ├── core/       lifecycle, modules, deterministic update foundation
│   └── platform/   time, input and window/platform boundaries
├── apps/           engine-owned executables and sandboxes
├── tests/          automated engine verification
├── docs/           architecture, roadmap and engineering documentation
├── sdk/            future stable game-facing SDK
├── editor/         future TrillionEngine editor
└── tools/          future build, asset and packaging tools

RideGlobal  ── game harness ──> TrillionEngine SDK
AppForge    ── adapter ───────> TrillionEngine CLI/SDK
```

## Design rules

1. Engine and games remain separate products and repositories.
2. Game code consumes stable public engine interfaces rather than reaching into engine internals.
3. TrillionEngine is an independent implementation. Proprietary game-engine source code is not copied or reverse engineered.
4. Third-party dependencies must be reviewed for commercial compatibility and recorded in `THIRD_PARTY_NOTICES.md` before production adoption.
5. Core systems are designed as independently replaceable modules.
6. A feature is not considered implemented until it builds, runs, and has meaningful verification.

## Build

Requirements:

- CMake 3.24+
- A C++20 compiler

Linux/macOS:

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
ctest --test-dir build --output-on-failure
./build/trillion_sandbox
```

For multi-config generators such as Visual Studio:

```powershell
cmake -S . -B build
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
```

## Roadmap

The engine is being built in verified layers:

1. Core runtime
2. Platform/window/input
3. Rendering
4. World/entity systems
5. Physics and animation
6. Audio and UI
7. Networking and replay
8. Large-world streaming
9. Editor and SDK
10. Production packaging and RideGlobal integration

See [docs/ROADMAP.md](docs/ROADMAP.md) and [docs/ARCHITECTURE.md](docs/ARCHITECTURE.md).

## Intellectual property and licensing

Copyright © 2026 TrillionAi Tech Limited / Anselm Perkins. All rights reserved.

The repository is publicly viewable, but no license grant is made unless a specific license is added later. See [LEGAL.md](LEGAL.md) and [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md).


## 93-domain master backbone

TrillionEngine's complete top-level architecture is locked in at **93 reserved domains**. These domains define the long-term engine, tooling, cloud, creator, security, simulation, SDK and future-technology boundaries.

See [docs/93_DOMAIN_MASTER_BACKBONE.md](docs/93_DOMAIN_MASTER_BACKBONE.md).

Reserved architecture is not implemented capability. Every domain must progress through reserved, scaffolded, implemented, verified and production states.
