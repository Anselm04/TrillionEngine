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

TrillionEngine's complete top-level architecture is locked in at **93 reserved domains**. This list is intentionally visible in the README so the repository homepage shows the full long-term scope.

1. **Core Runtime / Engine Kernel**
2. **Memory Management**
3. **Jobs / Concurrency / Async Systems**
4. **Math / Geometry / Numerics**
5. **Reflection / Metadata / Serialization**
6. **Platform Abstraction**
7. **Rendering Hardware Interface**
8. **Render Graph / Frame Orchestration**
9. **Geometry / Visibility / Culling**
10. **Texture / Image Systems**
11. **Shader System**
12. **Material System**
13. **Lighting / Shadows / GI**
14. **Post-Processing / HDR / Image Quality**
15. **VFX / Particles / Effects**
16. **Asset / Content Pipeline**
17. **DCC Tool Integrations**
18. **World / ECS / Scene System**
19. **Large-World Streaming**
20. **Terrain / Vegetation / Water**
21. **Procedural Generation**
22. **Physics**
23. **Advanced Simulation**
24. **Character Technology**
25. **Vehicle Framework**
26. **Animation / IK / Motion Matching**
27. **Facial Animation / Performance Capture**
28. **Camera Systems**
29. **Cinematics / Sequencer / Virtual Production**
30. **Audio**
31. **Video / Media**
32. **Runtime UI**
33. **Localization**
34. **Accessibility**
35. **AI / Navigation**
36. **NPC Agent Systems**
37. **Gameplay Framework**
38. **Visual Scripting**
39. **Native Scripting / Plugin System**
40. **Dialogue / Narrative / Quest Tools**
41. **Networking**
42. **Multiplayer Replication / Prediction / Rollback**
43. **Replay / Spectator / Broadcast**
44. **Persistence / Saves / Profiles**
45. **Online Services**
46. **Massive Persistent Worlds**
47. **LiveOps**
48. **Economy / Commerce / Entitlements**
49. **Social / Community**
50. **UGC / Creator Platform**
51. **Modding SDK**
52. **Package / Plugin Ecosystem**
53. **Anti-Cheat / Integrity**
54. **Security Engineering**
55. **Privacy / Compliance / Safety**
56. **XR / VR / AR / Spatial Computing**
57. **Geospatial / GIS / Digital Twins**
58. **Photogrammetry / LiDAR / Scan Pipeline**
59. **AI / ML Runtime**
60. **Advanced Rendering Research**
61. **Neural Rendering / Future GPU Features**
62. **Editor**
63. **Editor Collaboration / Multi-User Editing**
64. **Source Control Integration**
65. **Live Coding / Hot Reload**
66. **Build System / Toolchain**
67. **Distributed Build Farm**
68. **Asset Build Farm**
69. **Packaging / Deployment**
70. **Launcher / Updater**
71. **Cloud Infrastructure**
72. **Dedicated Server Orchestration**
73. **Cloud Gaming / Remote Rendering**
74. **Telemetry / Observability**
75. **Crash Reporting / Diagnostics**
76. **CPU / GPU / Memory / Network Profiling**
77. **Automated QA / Playtest Bots**
78. **Testing / Certification**
79. **Performance / Scalability / Hardware Profiles**
80. **Benchmark Laboratory**
81. **Developer Experience / CLI**
82. **Project Generator / Templates**
83. **Documentation Platform**
84. **Engine Version Manager**
85. **Migration / Compatibility Tools**
86. **Engine Distribution / SDK Packaging**
87. **Developer Portal / Marketplace**
88. **Content Provenance / Licensing / SBOM**
89. **Robotics / Simulation Extensions**
90. **Synthetic Data / ML Training Support**
91. **RideGlobal Harness**
92. **AppForge Harness**
93. **Future Hardware / Unknown Technology Extension Layer**

These are architectural reservations, not claims of implementation. Every domain progresses through:

`reserved → scaffolded → implemented → verified → production`

The authoritative detailed version is maintained in [docs/93_DOMAIN_MASTER_BACKBONE.md](docs/93_DOMAIN_MASTER_BACKBONE.md), with machine-readable status in [engine/subsystem_registry.json](engine/subsystem_registry.json).

## Permanent development principle

TrillionEngine is expected to evolve continuously for many years:

```text
Architecture
→ Reserve
→ Scaffold
→ Implement
→ Build
→ Test
→ Profile
→ Integrate
→ Playtest
→ Measure
→ Feedback
→ Fix
→ Optimize
→ Refactor
→ Compatibility Verify
→ Security Verify
→ Release Checkpoint
→ Repeat
```

Unknown future technologies must integrate through versioned interfaces, capability discovery, adapters, plugins or replaceable backends rather than forcing architectural rewrites.


## Third-party ecosystem and Certified Partner boundary

TrillionEngine owns the public interfaces used by third-party integrations. Third-party implementations remain replaceable adapters behind versioned engine-owned contracts rather than becoming trusted engine internals.

Permanent rules:

- untrusted/community/partner executable code defaults to out-of-process sandbox execution;
- third-party integrations receive only explicitly granted brokered capabilities;
- third-party code is not directly granted secret-store access, signing authority, recovery control, payment credentials, owner identity, repository administration, raw host-process memory or arbitrary host execution;
- executable packages require identity, digest, signature/provenance evidence, SBOM evidence, vulnerability-scan evidence, API compatibility and license/commercial approval before activation;
- integrations can be quarantined or revoked by adapter identity, package digest or revocation identity without redesigning the engine;
- critical security incidents may trigger immediate quarantine, while non-security contractual/provider transitions should use controlled migration where safe;
- TrillionAi may operate a future **TrillionEngine Certified Partner Program** for versioned, scoped, security-verified commercial and technology integrations;
- certification never overrides the engine security boundary or grants privileged core access.

See [docs/THIRD_PARTY_SECURITY_MODEL.md](docs/THIRD_PARTY_SECURITY_MODEL.md) and [docs/CERTIFIED_PARTNER_PROGRAM.md](docs/CERTIFIED_PARTNER_PROGRAM.md).
