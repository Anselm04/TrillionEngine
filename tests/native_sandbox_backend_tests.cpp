#include "TestSupport.hpp"
#include "trillion/security/NativeSandboxBackend.hpp"

#include <algorithm>
#include <string>

using namespace trillion::security;

namespace {

bool hasControl(
    const IsolationCapabilities& capabilities,
    IsolationControl control) {
    return std::find(
        capabilities.enforced.begin(),
        capabilities.enforced.end(),
        control) != capabilities.enforced.end();
}

} // namespace

int main() {
    auto backend = createNativeSandboxBackend();
    TRILLION_TEST_CHECK(backend != nullptr);

    const auto capabilities = backend->capabilities();
    TRILLION_TEST_CHECK(hasControl(
        capabilities, IsolationControl::ProcessBoundary));
    TRILLION_TEST_CHECK(hasControl(
        capabilities, IsolationControl::MemoryIsolation));
    TRILLION_TEST_CHECK(hasControl(
        capabilities, IsolationControl::EnvironmentScrubbed));
    TRILLION_TEST_CHECK(hasControl(
        capabilities, IsolationControl::SecretInheritanceBlocked));
    TRILLION_TEST_CHECK(hasControl(
        capabilities, IsolationControl::CpuQuota));
    TRILLION_TEST_CHECK(hasControl(
        capabilities, IsolationControl::MemoryQuota));
    TRILLION_TEST_CHECK(hasControl(
        capabilities, IsolationControl::CrashContainment));
    TRILLION_TEST_CHECK(hasControl(
        capabilities, IsolationControl::RestartableWorkload));

#if defined(_WIN32)
    TRILLION_TEST_CHECK(
        nativeSandboxPlatform() == NativeSandboxPlatform::Windows);
    TRILLION_TEST_CHECK(
        backend->name() == "trillion-windows-native");
    TRILLION_TEST_CHECK(hasControl(
        capabilities, IsolationControl::ChildProcessRestricted));
#elif defined(__APPLE__) && defined(__MACH__)
    TRILLION_TEST_CHECK(
        nativeSandboxPlatform() == NativeSandboxPlatform::MacOS);
    TRILLION_TEST_CHECK(
        backend->name() == "trillion-macos-native");
    TRILLION_TEST_CHECK(hasControl(
        capabilities, IsolationControl::NetworkDenyByDefault));
#elif defined(__linux__)
    TRILLION_TEST_CHECK(
        nativeSandboxPlatform() == NativeSandboxPlatform::Linux);
    TRILLION_TEST_CHECK(
        backend->name() == "trillion-linux-native");
    TRILLION_TEST_CHECK(hasControl(
        capabilities, IsolationControl::ChildProcessRestricted));
#else
    TRILLION_TEST_CHECK(false);
#endif

    return 0;
}
