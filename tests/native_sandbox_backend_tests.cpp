#include "TestSupport.hpp"
#include "trillion/security/NativeSandboxBackend.hpp"

#include <algorithm>
#include <chrono>
#include <filesystem>
#include <fstream>
#include <string>
#include <thread>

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

std::filesystem::path probeExecutablePath(
    const std::filesystem::path& testExecutable) {
    auto directory = std::filesystem::absolute(testExecutable).parent_path();
#if defined(_WIN32)
    return directory / "trillion_filesystem_sandbox_probe.exe";
#else
    return directory / "trillion_filesystem_sandbox_probe";
#endif
}

bool waitForProof(const std::filesystem::path& proof) {
    using namespace std::chrono_literals;
    for (int attempt = 0; attempt < 100; ++attempt) {
        if (std::filesystem::exists(proof)) {
            return true;
        }
        std::this_thread::sleep_for(50ms);
    }
    return false;
}

} // namespace

int main(int argc, char** argv) {
    TRILLION_TEST_CHECK(argc > 0);

    auto backend = createNativeSandboxBackend();
    TRILLION_TEST_CHECK(backend != nullptr);

    const auto capabilities = backend->capabilities();
    TRILLION_TEST_CHECK(hasControl(
        capabilities, IsolationControl::ProcessBoundary));
    TRILLION_TEST_CHECK(hasControl(
        capabilities, IsolationControl::MemoryIsolation));
    TRILLION_TEST_CHECK(hasControl(
        capabilities, IsolationControl::FilesystemDenyByDefault));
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
#elif defined(__linux__) && !defined(__ANDROID__)
    TRILLION_TEST_CHECK(
        nativeSandboxPlatform() == NativeSandboxPlatform::Linux);
    TRILLION_TEST_CHECK(
        backend->name() == "trillion-linux-native");
    TRILLION_TEST_CHECK(hasControl(
        capabilities, IsolationControl::ChildProcessRestricted));
#else
    TRILLION_TEST_CHECK(false);
#endif

    namespace fs = std::filesystem;
    const auto unique = std::to_string(
        std::chrono::steady_clock::now().time_since_epoch().count());
    const fs::path base =
        fs::temp_directory_path() / ("trillion-fs-isolation-" + unique);
    const fs::path root = base / "sandbox-root";
    const fs::path denied = base / "trillion-denied-probe.txt";
    const fs::path proof = root / "filesystem-isolation-passed.txt";
    const fs::path probe = probeExecutablePath(argv[0]);

    std::error_code error;
    fs::create_directories(root, error);
    TRILLION_TEST_CHECK(!error);
    TRILLION_TEST_CHECK(fs::is_regular_file(probe));

    {
        std::ofstream secret(denied, std::ios::binary | std::ios::trunc);
        TRILLION_TEST_CHECK(static_cast<bool>(secret));
        secret << "outside-sandbox-secret";
    }

    WorkloadSpec workload;
    workload.workloadId = "native.filesystem.probe." + unique;
    workload.executable = probe.string();
    workload.sandboxRoot = root.string();

    TRILLION_TEST_CHECK(backend->launch(workload));
    const bool isolated = waitForProof(proof);
    backend->terminate(workload.workloadId);

    TRILLION_TEST_CHECK(isolated);
    TRILLION_TEST_CHECK(fs::exists(root / "allowed.txt"));
    TRILLION_TEST_CHECK(fs::exists(denied));

    fs::remove_all(base, error);
    TRILLION_TEST_CHECK(!error);

    return 0;
}
