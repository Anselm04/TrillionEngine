#include "TestSupport.hpp"
#include "trillion/security/FilesystemBroker.hpp"
#include "trillion/security/NativeSandboxBackend.hpp"

#include <algorithm>
#include <chrono>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <string>
#include <thread>
#include <vector>

using namespace trillion::security;

#if defined(__has_feature)
#  if __has_feature(address_sanitizer)
#    define TRILLION_TEST_ASAN 1
#  endif
#endif
#if defined(__SANITIZE_ADDRESS__)
#  define TRILLION_TEST_ASAN 1
#endif
#ifndef TRILLION_TEST_ASAN
#  define TRILLION_TEST_ASAN 0
#endif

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
    const auto directory =
        std::filesystem::absolute(testExecutable).parent_path();
#if defined(_WIN32)
    return directory / "trillion_sandbox_filesystem_probe.exe";
#else
    return directory / "trillion_sandbox_filesystem_probe";
#endif
}

bool waitForFile(const std::filesystem::path& path) {
    using namespace std::chrono_literals;
    for (int attempt = 0; attempt < 100; ++attempt) {
        if (std::filesystem::exists(path)) {
            return true;
        }
        std::this_thread::sleep_for(50ms);
    }
    return false;
}

std::vector<std::string> readLines(const std::filesystem::path& path) {
    std::ifstream input(path);
    std::vector<std::string> lines;
    std::string line;
    while (std::getline(input, line)) {
        lines.push_back(line);
    }
    return lines;
}

void setProbeSecret() {
#if defined(_WIN32)
    TRILLION_TEST_CHECK(_putenv_s(
        "TRILLION_TEST_SECRET",
        "must-not-cross-sandbox") == 0);
#else
    TRILLION_TEST_CHECK(setenv(
        "TRILLION_TEST_SECRET",
        "must-not-cross-sandbox",
        1) == 0);
#endif
}

void clearProbeSecret() {
#if defined(_WIN32)
    (void)_putenv_s("TRILLION_TEST_SECRET", "");
#else
    (void)unsetenv("TRILLION_TEST_SECRET");
#endif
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
    TRILLION_TEST_CHECK(hasControl(
        capabilities, IsolationControl::MemoryQuota));
#elif defined(__APPLE__) && defined(__MACH__)
    TRILLION_TEST_CHECK(
        nativeSandboxPlatform() == NativeSandboxPlatform::MacOS);
    TRILLION_TEST_CHECK(
        backend->name() == "trillion-macos-native");
    TRILLION_TEST_CHECK(hasControl(
        capabilities, IsolationControl::NetworkDenyByDefault));
    TRILLION_TEST_CHECK(!hasControl(
        capabilities, IsolationControl::MemoryQuota));
#elif defined(__linux__) && !defined(__ANDROID__)
    TRILLION_TEST_CHECK(
        nativeSandboxPlatform() == NativeSandboxPlatform::Linux);
    TRILLION_TEST_CHECK(
        backend->name() == "trillion-linux-native");
    TRILLION_TEST_CHECK(hasControl(
        capabilities, IsolationControl::ChildProcessRestricted));
    TRILLION_TEST_CHECK(hasControl(
        capabilities, IsolationControl::MemoryQuota));
#else
    TRILLION_TEST_CHECK(false);
#endif

    namespace fs = std::filesystem;
    const auto unique = std::to_string(
        std::chrono::steady_clock::now().time_since_epoch().count());
    const fs::path base =
        fs::temp_directory_path() / ("trillion-fs-isolation-" + unique);
    const fs::path root = base / "sandbox-root";
    const fs::path forbidden = base / "forbidden.txt";
    const fs::path escaped = base / "escaped.txt";
    const fs::path result = root / "probe-result.txt";
    const fs::path probe = probeExecutablePath(argv[0]);

    std::error_code error;
    fs::create_directories(root, error);
    TRILLION_TEST_CHECK(!error);
    TRILLION_TEST_CHECK(fs::is_regular_file(probe));

    {
        std::ofstream secret(forbidden, std::ios::binary | std::ios::trunc);
        TRILLION_TEST_CHECK(static_cast<bool>(secret));
        secret << "outside-sandbox-secret";
    }

    WorkloadSpec invalidWorkload;
    invalidWorkload.workloadId = "native.filesystem.unbrokered." + unique;
    invalidWorkload.executable = probe.string();
    TRILLION_TEST_CHECK(!backend->launch(invalidWorkload));

    FilesystemPolicy filesystemPolicy;
    filesystemPolicy.grants.push_back({
        root,
        true,
        true,
        true,
        true
    });
    FilesystemBroker broker(std::move(filesystemPolicy));

    const auto writableRoot =
        broker.authorizeMutableRoot(root);
    TRILLION_TEST_CHECK(writableRoot.decision.allowed);
    TRILLION_TEST_CHECK(writableRoot.path.valid());
    TRILLION_TEST_CHECK(
        writableRoot.path.scope() == BrokeredPathScope::MutableRoot);
    TRILLION_TEST_CHECK(broker.revalidate(writableRoot.path));

    setProbeSecret();

    WorkloadSpec workload;
    workload.workloadId = "native.filesystem.probe." + unique;
    workload.executable = probe.string();
    workload.sandboxRoot = writableRoot.path;

    TRILLION_TEST_CHECK(backend->launch(workload));
    const bool completed = waitForFile(result);
    backend->terminate(workload.workloadId);
    clearProbeSecret();

    TRILLION_TEST_CHECK(completed);
    TRILLION_TEST_CHECK(!fs::exists(escaped));

    const auto lines = readLines(result);
    TRILLION_TEST_CHECK(lines.size() == 3);
    TRILLION_TEST_CHECK(lines[0] == "read-denied");
    TRILLION_TEST_CHECK(lines[1] == "write-denied");
    TRILLION_TEST_CHECK(lines[2] == "secret-blocked");

    fs::remove_all(base, error);
    TRILLION_TEST_CHECK(!error);

    return 0;
}
