#pragma once

#include <cstdint>

namespace trillion::third_party {

enum class Capability : std::uint32_t {
    Logging = 0,
    TelemetrySubmit,
    ReadProjectAssets,
    WriteDerivedAssets,
    NetworkBrokered,
    GpuBrokered,
    AudioBrokered,
    InputBrokered,
    CloudBrokered,
    CommerceBrokered,

    // Privileged authorities are never directly grantable to third-party code.
    SecretStore,
    SigningAuthority,
    RecoveryControl,
    PaymentCredentials,
    OwnerIdentity,
    RepositoryAdministration,
    HostProcessMemory,
    ArbitraryHostExecution
};

constexpr bool isNeverGrantable(Capability capability) noexcept {
    switch (capability) {
        case Capability::SecretStore:
        case Capability::SigningAuthority:
        case Capability::RecoveryControl:
        case Capability::PaymentCredentials:
        case Capability::OwnerIdentity:
        case Capability::RepositoryAdministration:
        case Capability::HostProcessMemory:
        case Capability::ArbitraryHostExecution:
            return true;
        default:
            return false;
    }
}

} // namespace trillion::third_party
