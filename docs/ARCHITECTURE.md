# Architecture

TrillionEngine is split into three boundaries:

1. **Engine runtime** — reusable native systems that know nothing about a specific game.
2. **Game SDK/harness** — the stable contract games use to plug gameplay and content into the engine.
3. **Tooling/editor** — development-time applications that consume public engine APIs rather than private implementation details.

## Dependency direction

```text
Game code / RideGlobal
        |
        v
TrillionEngine SDK
        |
        v
Engine runtime modules
        |
        v
Platform + graphics + operating-system APIs
```

Dependencies flow downward only. Engine runtime code must never depend on RideGlobal or AppForge.

## Module model

Engine subsystems implement the `trillion::core::Module` lifecycle. Modules are registered before engine startup, start in registration order, and shut down in reverse order. If startup fails, previously-started modules are rolled back.

Future renderer, input, audio, networking, physics and editor services will sit behind explicit interfaces so implementations can evolve without forcing game code to depend on internal details.

## Verification rule

Documentation is not capability. A subsystem becomes implemented only when it has executable code and appropriate build/runtime/test evidence.
