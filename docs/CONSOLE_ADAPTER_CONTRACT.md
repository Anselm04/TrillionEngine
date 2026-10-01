# Console Adapter Contract

TrillionEngine owns the console integration boundary.

The public Core Runtime must never depend directly on proprietary console SDK headers, types, libraries or private platform APIs. Xbox, PlayStation and Nintendo implementations attach through the same versioned `IConsolePlatformAdapter` contract.

## The plug

Each console backend supplies:

- a stable console-family identity,
- a versioned TrillionEngine adapter API,
- an official SDK/toolchain binding owned by the backend,
- capability discovery,
- platform-service lifecycle,
- graphics backend binding,
- controller/input backend binding,
- storage/save backend binding,
- online-services backend binding,
- packaging/release backend binding.

The Core Runtime sees only the TrillionEngine-owned interface.

## Restricted SDK boundary

Vendor SDK objects and headers must remain inside restricted platform implementation directories and must not leak into public Core headers.

No proprietary SDK code is committed to the public repository unless the applicable platform-holder agreement explicitly permits it.

## Certification progression

1. Architecture Ready
2. SDK Required
3. Toolchain Verified
4. Hardware Verified
5. Platform Certified

A console backend does not advance states without corresponding evidence.

## Current state

Xbox, PlayStation and Nintendo adapter sockets exist in Core and are marked `SdkRequired`. Their future official implementations can attach without changing the public Core contract.
