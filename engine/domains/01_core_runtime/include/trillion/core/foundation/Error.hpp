#pragma once

#include <cstdint>
#include <source_location>
#include <string>
#include <utility>

namespace trillion::core::foundation {

enum class ErrorCode : std::uint16_t {
    None = 0,
    InvalidArgument,
    InvalidState,
    NotFound,
    AlreadyExists,
    DependencyFailure,
    StartupFailure,
    ShutdownFailure,
    Unsupported,
    PermissionDenied,
    Timeout,
    Cancelled,
    ResourceExhausted,
    CorruptionDetected,
    VersionMismatch,
    InternalFailure
};

struct Error final {
    ErrorCode code{ErrorCode::None};
    std::string message{};
    std::source_location location{};

    [[nodiscard]] static Error make(
        ErrorCode codeValue,
        std::string messageValue,
        std::source_location where = std::source_location::current()) {
        return Error{codeValue, std::move(messageValue), where};
    }

    [[nodiscard]] bool ok() const noexcept {
        return code == ErrorCode::None;
    }
};

} // namespace trillion::core::foundation
