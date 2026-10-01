# Runtime Profile Contract

The Core Runtime must adapt to the machine it is running on instead of assuming every target behaves like a desktop PC.

A `RuntimeProfile` combines:

- platform identity,
- CPU architecture,
- device class,
- execution environment,
- address width and byte order,
- known resource limits,
- behavioral/runtime traits,
- versioned named capabilities.

The Platform domain is responsible for detecting real device properties. Core Runtime only owns the neutral contract and validation rules.

Unknown values remain unknown rather than being guessed. New platform features can be exposed through versioned capability identifiers without changing the core ABI for every new device feature.

Examples include touch, haptics, sensors, platform services, storage models, threading models and future device capabilities.

Representation is not certification. A target becomes supported only after the relevant compiler/toolchain build and runtime verification gates exist.
