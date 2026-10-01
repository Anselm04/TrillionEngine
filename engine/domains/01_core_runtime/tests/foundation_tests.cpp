#include "trillion/core/foundation/ApiVersion.hpp"
#include "trillion/core/foundation/CapabilitySet.hpp"
#include "trillion/core/foundation/Error.hpp"
#include "trillion/core/foundation/Lifecycle.hpp"
#include "trillion/core/foundation/Result.hpp"
#include "trillion/core/foundation/StrongId.hpp"

#include <cassert>
#include <cstdint>
#include <string>

namespace {

struct EntityTag;
using EntityId = trillion::core::foundation::StrongId<EntityTag>;

void testResult() {
    using namespace trillion::core::foundation;

    auto success = Result<int>::success(42);
    assert(success);
    assert(success.value() != nullptr);
    assert(*success.value() == 42);
    assert(success.error() == nullptr);

    auto failure = Result<int>::failure(
        Error::make(ErrorCode::InvalidArgument, "bad input"));
    assert(!failure);
    assert(failure.value() == nullptr);
    assert(failure.error() != nullptr);
    assert(failure.error()->code == ErrorCode::InvalidArgument);

    const auto voidSuccess = Result<void>::success();
    assert(voidSuccess);
    assert(voidSuccess.error() == nullptr);
}

void testStrongId() {
    constexpr EntityId invalid{};
    constexpr EntityId first{1};
    constexpr EntityId second{2};

    static_assert(!invalid.valid());
    static_assert(first.valid());
    static_assert(first < second);

    assert(first.value() == std::uint64_t{1});
}

void testApiVersion() {
    using trillion::core::foundation::ApiVersion;

    const ApiVersion current{2, 4, 1};
    assert(current.toString() == "2.4.1");
    assert(current.supports(ApiVersion{2, 0, 0}));
    assert(current.supports(ApiVersion{2, 4, 1}));
    assert(!current.supports(ApiVersion{2, 5, 0}));
    assert(!current.supports(ApiVersion{3, 0, 0}));
}

void testLifecycle() {
    using namespace trillion::core::foundation;

    assert(canTransition(
        LifecycleState::Constructed,
        LifecycleState::Configured));
    assert(canTransition(
        LifecycleState::Configured,
        LifecycleState::Starting));
    assert(canTransition(
        LifecycleState::Starting,
        LifecycleState::Running));
    assert(!canTransition(
        LifecycleState::Running,
        LifecycleState::Constructed));

    const auto invalid = validateTransition(
        LifecycleState::Running,
        LifecycleState::Constructed);
    assert(!invalid);
    assert(invalid.error() != nullptr);
    assert(invalid.error()->code == ErrorCode::InvalidState);
}

void testCapabilities() {
    using namespace trillion::core::foundation;

    CapabilitySet capabilities;

    const auto first = capabilities.registerCapability(
        "trillion.core.runtime",
        ApiVersion{1, 0, 0});
    assert(first);
    assert(capabilities.size() == 1);
    assert(capabilities.contains("trillion.core.runtime"));
    assert(capabilities.supports(
        "trillion.core.runtime",
        ApiVersion{1, 0, 0}));
    assert(!capabilities.supports(
        "trillion.core.runtime",
        ApiVersion{2, 0, 0}));

    const auto duplicate = capabilities.registerCapability(
        "trillion.core.runtime",
        ApiVersion{1, 1, 0});
    assert(!duplicate);
    assert(duplicate.error() != nullptr);
    assert(duplicate.error()->code == ErrorCode::AlreadyExists);

    const auto empty = capabilities.registerCapability("", ApiVersion{});
    assert(!empty);
    assert(empty.error() != nullptr);
    assert(empty.error()->code == ErrorCode::InvalidArgument);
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
