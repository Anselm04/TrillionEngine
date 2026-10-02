#include "TestSupport.hpp"
#include "trillion/security/NativeSandboxBackend.hpp"

#include <algorithm>
#include <chrono>
#include <cstdlib>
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
    TRILLION_TEST_CHECK(hasControl(
        capabilities, IsolationControl::FilesystemDenyByDefault));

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

    const auto base = std::filesystem::temp_directory_path() /
        "trillion-native-sandbox-test";
    const auto sandboxRoot = base / "sandbox";
    const auto forbidden = base / "forbidden.txt";
    const auto escaped = base / "escaped.txt";
    const auto resultFile = sandboxRoot / "probe-result.txt";

    std::error_code error;
    std::filesystem::remove_all(base, error);
    error.clear();
    std::filesystem::create_directories(sandboxRoot, error);
    TRILLION_TEST_CHECK(!error);

    {
        std::ofstream marker(forbidden, std::ios::trunc);
        TRILLION_TEST_CHECK(static_cast<bool>(marker));
        marker << "must remain inaccessible";
    }

#if defined(_WIN32)
    _putenv_s("TRILLION_TEST_SECRET", "must-not-leak");
#else
    setenv("TRILLION_TEST_SECRET", "must-not-leak", 1);
#endif

    const WorkloadSpec workload{
        "filesystem-probe",
        TRILLION_SANDBOX_PROBE_PATH,
        sandboxRoot.string(),
        {}
    };

    TRILLION_TEST_CHECK(backend->launch(workload));

    bool resultReady = false;
    for (int attempt = 0; attempt < 100; ++attempt) {
        if (std::filesystem::exists(resultFile)) {
            resultReady = true;
            break;
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(50));
    }

    backend->terminate(workload.workloadId);
    TRILLION_TEST_CHECK(resultReady);

    std::ifstream result(resultFile);
    TRILLION_TEST_CHECK(static_cast<bool>(result));

    std::string readStatus;
    std::string writeStatus;
    std::string secretStatus;
    std::getline(result, readStatus);
    std::getline(result, writeStatus);
    std::getline(result, secretStatus);

    TRILLION_TEST_CHECK(readStatus == "read-denied");
    TRILLION_TEST_CHECK(writeStatus == "write-denied");
    TRILLION_TEST_CHECK(secretStatus == "secret-blocked");
    TRILLION_TEST_CHECK(!std::filesystem::exists(escaped));

    std::filesystem::remove_all(base, error);
    return 0;
}
