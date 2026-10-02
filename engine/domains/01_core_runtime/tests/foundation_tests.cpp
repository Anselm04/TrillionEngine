#include "trillion/core/foundation/ApiVersion.hpp"
#include "../../../../tests/TestSupport.hpp"
#include "trillion/core/foundation/CapabilitySet.hpp"
#include "trillion/core/foundation/Error.hpp"
#include "trillion/core/foundation/Lifecycle.hpp"
#include "trillion/core/foundation/Result.hpp"
#include "trillion/core/foundation/StrongId.hpp"

#include <array>
#include <cstdint>
#include <string>

namespace {

struct EntityTag;
using EntityId = trillion::core::foundation::StrongId<EntityTag>;

void testResult() {
    using namespace trillion::core::foundation;

    auto success = Result<int>::success(42);
    TRILLION_TEST_CHECK(success);
    TRILLION_TEST_CHECK(success.value() != nullptr);
    TRILLION_TEST_CHECK(*success.value() == 42);
    TRILLION_TEST_CHECK(success.error() == nullptr);

    auto failure = Result<int>::failure(
        Error::make(ErrorCode::InvalidArgument, "bad input"));
    TRILLION_TEST_CHECK(!failure);
    TRILLION_TEST_CHECK(failure.value() == nullptr);
    TRILLION_TEST_CHECK(failure.error() != nullptr);
    TRILLION_TEST_CHECK(failure.error()->code == ErrorCode::InvalidArgument);

    const auto voidSuccess = Result<void>::success();
    TRILLION_TEST_CHECK(voidSuccess);
    TRILLION_TEST_CHECK(voidSuccess.error() == nullptr);
}

void testStrongId() {
    constexpr EntityId invalid{};
    constexpr EntityId first{1};
    constexpr EntityId second{2};

    static_assert(!invalid.valid());
    static_assert(first.valid());
    static_assert(first < second);

    TRILLION_TEST_CHECK(first.value() == std::uint64_t{1});
}

void testApiVersion() {
    using trillion::core::foundation::ApiVersion;

    const ApiVersion current{2, 4, 1};
    TRILLION_TEST_CHECK(current.toString() == "2.4.1");
    TRILLION_TEST_CHECK(current.supports(ApiVersion{2, 0, 0}));
    TRILLION_TEST_CHECK(current.supports(ApiVersion{2, 4, 1}));
    TRILLION_TEST_CHECK(!current.supports(ApiVersion{2, 5, 0}));
    TRILLION_TEST_CHECK(!current.supports(ApiVersion{3, 0, 0}));
}

void testLifecycle() {
    using namespace trillion::core::foundation;

    constexpr std::array states{
        LifecycleState::Constructed,
        LifecycleState::Configured,
        LifecycleState::Starting,
        LifecycleState::Running,
        LifecycleState::Stopping,
        LifecycleState::Stopped,
        LifecycleState::Failed
    };

    const auto expectedTransition = [](
        LifecycleState from,
        LifecycleState to) noexcept {
        switch (from) {
        case LifecycleState::Constructed:
            return to == LifecycleState::Configured ||
                   to == LifecycleState::Failed;
        case LifecycleState::Configured:
            return to == LifecycleState::Starting ||
                   to == LifecycleState::Failed;
        case LifecycleState::Starting:
            return to == LifecycleState::Running ||
                   to == LifecycleState::Stopping ||
                   to == LifecycleState::Failed;
        case LifecycleState::Running:
            return to == LifecycleState::Stopping ||
                   to == LifecycleState::Failed;
        case LifecycleState::Stopping:
            return to == LifecycleState::Stopped ||
                   to == LifecycleState::Failed;
        case LifecycleState::Stopped:
            return to == LifecycleState::Configured ||
                   to == LifecycleState::Starting ||
                   to == LifecycleState::Failed;
        case LifecycleState::Failed:
            return to == LifecycleState::Stopping ||
                   to == LifecycleState::Stopped ||
                   to == LifecycleState::Configured;
        }
        return false;
    };

    for (const auto from : states) {
        TRILLION_TEST_CHECK(toString(from) != "unknown");

        for (const auto to : states) {
            const bool expected = expectedTransition(from, to);
            TRILLION_TEST_CHECK(
                canTransition(from, to) == expected);

            const auto validation =
                validateTransition(from, to);
            TRILLION_TEST_CHECK(
                static_cast<bool>(validation) == expected);

            if (!expected) {
                TRILLION_TEST_CHECK(
                    validation.error() != nullptr);
                TRILLION_TEST_CHECK(
                    validation.error()->code ==
                    ErrorCode::InvalidState);
                TRILLION_TEST_CHECK(
                    validation.error()->message.find(
                        toString(from)) != std::string::npos);
                TRILLION_TEST_CHECK(
                    validation.error()->message.find(
                        toString(to)) != std::string::npos);
            }
        }
    }

    // No state is silently self-idempotent; callers must deliberately choose
    // whether a repeated lifecycle command is accepted by their own layer.
    for (const auto state : states) {
        TRILLION_TEST_CHECK(
            !canTransition(state, state));
    }
}

void testCapabilities() {
    using namespace trillion::core::foundation;

    CapabilitySet capabilities;

    const auto first = capabilities.registerCapability(
        "trillion.core.runtime",
        ApiVersion{1, 0, 0});
    TRILLION_TEST_CHECK(first);
    TRILLION_TEST_CHECK(capabilities.size() == 1);
    TRILLION_TEST_CHECK(capabilities.contains("trillion.core.runtime"));
    TRILLION_TEST_CHECK(capabilities.supports(
        "trillion.core.runtime",
        ApiVersion{1, 0, 0}));
    TRILLION_TEST_CHECK(!capabilities.supports(
        "trillion.core.runtime",
        ApiVersion{2, 0, 0}));

    const auto duplicate = capabilities.registerCapability(
        "trillion.core.runtime",
        ApiVersion{1, 1, 0});
    TRILLION_TEST_CHECK(!duplicate);
    TRILLION_TEST_CHECK(duplicate.error() != nullptr);
    TRILLION_TEST_CHECK(duplicate.error()->code == ErrorCode::AlreadyExists);

    const auto empty = capabilities.registerCapability("", ApiVersion{});
    TRILLION_TEST_CHECK(!empty);
    TRILLION_TEST_CHECK(empty.error() != nullptr);
    TRILLION_TEST_CHECK(empty.error()->code == ErrorCode::InvalidArgument);
}

} // namespace

int main() {
    testResult();
    testStrongId();
    testApiVersion();
    testLifecycle();
    testCapabilities();
    return 0;
}
