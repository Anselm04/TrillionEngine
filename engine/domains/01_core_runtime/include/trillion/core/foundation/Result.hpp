#pragma once

#include "Error.hpp"

#include <optional>
#include <type_traits>
#include <utility>
#include <variant>

namespace trillion::core::foundation {

template <typename T>
class [[nodiscard]] Result final {
    static_assert(!std::is_same_v<std::remove_cv_t<T>, Error>,
                  "Result<Error> is ambiguous and is intentionally unsupported.");

public:
    [[nodiscard]] static Result success(T value) {
        return Result(std::move(value));
    }

    [[nodiscard]] static Result failure(Error error) {
        return Result(std::move(error));
    }

    [[nodiscard]] bool hasValue() const noexcept {
        return std::holds_alternative<T>(storage_);
    }

    [[nodiscard]] explicit operator bool() const noexcept {
        return hasValue();
    }

    [[nodiscard]] T* value() noexcept {
        return std::get_if<T>(&storage_);
    }

    [[nodiscard]] const T* value() const noexcept {
        return std::get_if<T>(&storage_);
    }

    [[nodiscard]] Error* error() noexcept {
        return std::get_if<Error>(&storage_);
    }

    [[nodiscard]] const Error* error() const noexcept {
        return std::get_if<Error>(&storage_);
    }

private:
    explicit Result(T value) : storage_(std::move(value)) {}
    explicit Result(Error error) : storage_(std::move(error)) {}

    std::variant<T, Error> storage_;
};

template <>
class [[nodiscard]] Result<void> final {
public:
    [[nodiscard]] static Result success() noexcept {
        return Result();
    }

    [[nodiscard]] static Result failure(Error error) {
        return Result(std::move(error));
    }

    [[nodiscard]] bool hasValue() const noexcept {
        return !error_.has_value();
    }

    [[nodiscard]] explicit operator bool() const noexcept {
        return hasValue();
    }

    [[nodiscard]] Error* error() noexcept {
        return error_ ? &*error_ : nullptr;
    }

    [[nodiscard]] const Error* error() const noexcept {
        return error_ ? &*error_ : nullptr;
    }

private:
    Result() = default;
    explicit Result(Error error) : error_(std::move(error)) {}

    std::optional<Error> error_;
};

} // namespace trillion::core::foundation
