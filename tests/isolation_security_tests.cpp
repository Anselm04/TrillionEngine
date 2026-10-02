#include "TestSupport.hpp"
#include "trillion/security/WorkloadSupervisor.hpp"

#include <algorithm>
#include <filesystem>
#include <string>
#include <vector>

using namespace trillion::security;

namespace {

class FakeBackend final : public SandboxBackend {
public:
    IsolationCapabilities caps;
    bool launchResult{true};
    bool launched{false};

    [[nodiscard]] std::string name() const override {
        return "fake";
    }

    [[nodiscard]] IsolationCapabilities capabilities() const override {
        return caps;
    }

    [[nodiscard]] bool launch(const WorkloadSpec&) override {
        launched = launchResult;
        return launchResult;
    }

    void terminate(const std::string&) override {}
};

} // namespace

int main() {
    namespace fs = std::filesystem;

    const auto base =
        fs::temp_directory_path() / "trillion-isolation-security-tests";
    const auto sandboxRoot = base / "sandbox-root";
    const auto readOnlyRoot = base / "read-only";

    std::error_code error;
    fs::remove_all(base, error);
    error.clear();
    fs::create_directories(sandboxRoot, error);
    TRILLION_TEST_CHECK(!error);
    fs::create_directories(readOnlyRoot, error);
    TRILLION_TEST_CHECK(!error);

    FilesystemPolicy filesystemPolicy;
    filesystemPolicy.grants.push_back({
        sandboxRoot,
        true,
        true,
        true,
        true
    });
    filesystemPolicy.grants.push_back({
        readOnlyRoot,
        true,
        false,
        false,
        false
    });
    FilesystemBroker broker(std::move(filesystemPolicy));

    const auto writable =
        broker.authorizeMutableRoot(sandboxRoot);
    const auto readOnly =
        broker.authorizeReadOnlyPath(readOnlyRoot);
    TRILLION_TEST_CHECK(writable.decision.allowed);
    TRILLION_TEST_CHECK(writable.path.valid());
    TRILLION_TEST_CHECK(
        writable.path.scope() == BrokeredPathScope::MutableRoot);
    TRILLION_TEST_CHECK(readOnly.decision.allowed);
    TRILLION_TEST_CHECK(readOnly.path.valid());
    TRILLION_TEST_CHECK(
        readOnly.path.scope() == BrokeredPathScope::ReadOnly);


    {
        FakeBackend backend;
        backend.caps.enforced = IsolationPolicy::pitBullDefault().required;
        WorkloadSupervisor supervisor(backend);

        const auto staleReadOnly =
            broker.authorizeReadOnlyPath(readOnlyRoot);
        TRILLION_TEST_CHECK(staleReadOnly.path.valid());
        TRILLION_TEST_CHECK(staleReadOnly.path.matchesCurrentObject());

        const auto originalReadOnly = base / "read-only-original";
        fs::rename(readOnlyRoot, originalReadOnly, error);
        TRILLION_TEST_CHECK(!error);
        fs::create_directories(readOnlyRoot, error);
        TRILLION_TEST_CHECK(!error);

        WorkloadSpec staleWorkload;
        staleWorkload.workloadId = "partner.renderer.stale";
        staleWorkload.executable = "/sandbox/adapter";
        staleWorkload.sandboxRoot = writable.path;
        staleWorkload.readOnlyPaths.push_back(staleReadOnly.path);

        const auto result = supervisor.launch(
            staleWorkload,
            IsolationPolicy::pitBullDefault());

        TRILLION_TEST_CHECK(
            result.status == LaunchStatus::RejectedInvalidWorkload);
        TRILLION_TEST_CHECK(!backend.launched);

        fs::remove_all(readOnlyRoot, error);
        TRILLION_TEST_CHECK(!error);
        fs::rename(originalReadOnly, readOnlyRoot, error);
        TRILLION_TEST_CHECK(!error);
    }

    {
        FakeBackend backend;
        backend.caps.enforced = IsolationPolicy::pitBullDefault().required;
        WorkloadSupervisor supervisor(backend);

        WorkloadSpec workload;
        workload.workloadId = "partner.renderer";
        workload.executable = "/sandbox/adapter";
        workload.sandboxRoot = writable.path;
        workload.readOnlyPaths.push_back(readOnly.path);

        const auto result = supervisor.launch(
            workload,
            IsolationPolicy::pitBullDefault());

        TRILLION_TEST_CHECK(result.status == LaunchStatus::Launched);
        TRILLION_TEST_CHECK(backend.launched);
    }

    {
        FakeBackend backend;
        backend.caps.enforced = IsolationPolicy::pitBullDefault().required;
        backend.caps.enforced.erase(
            std::remove(
                backend.caps.enforced.begin(),
                backend.caps.enforced.end(),
                IsolationControl::MemoryIsolation),
            backend.caps.enforced.end());

        WorkloadSupervisor supervisor(backend);

        WorkloadSpec workload;
        workload.workloadId = "partner.renderer";
        workload.executable = "/sandbox/adapter";
        workload.sandboxRoot = writable.path;

        const auto result = supervisor.launch(
            workload,
            IsolationPolicy::pitBullDefault());

        TRILLION_TEST_CHECK(
            result.status == LaunchStatus::RejectedInsufficientIsolation);
        TRILLION_TEST_CHECK(!backend.launched);
        TRILLION_TEST_CHECK(
            std::find(
                result.assessment.missing.begin(),
                result.assessment.missing.end(),
                IsolationControl::MemoryIsolation)
            != result.assessment.missing.end());
    }

    {
        FakeBackend backend;
        backend.caps.enforced = IsolationPolicy::pitBullDefault().required;
        WorkloadSupervisor supervisor(backend);

        const auto result = supervisor.launch(
            WorkloadSpec{},
            IsolationPolicy::pitBullDefault());

        TRILLION_TEST_CHECK(
            result.status == LaunchStatus::RejectedInvalidWorkload);
        TRILLION_TEST_CHECK(!backend.launched);
    }

    {
        FakeBackend backend;
        backend.caps.enforced = IsolationPolicy::pitBullDefault().required;
        WorkloadSupervisor supervisor(backend);

        WorkloadSpec wrongAccess;
        wrongAccess.workloadId = "partner.renderer";
        wrongAccess.executable = "/sandbox/adapter";
        wrongAccess.sandboxRoot = readOnly.path;

        const auto result = supervisor.launch(
            wrongAccess,
            IsolationPolicy::pitBullDefault());

        TRILLION_TEST_CHECK(
            result.status == LaunchStatus::RejectedInvalidWorkload);
        TRILLION_TEST_CHECK(!backend.launched);
    }

    {
        FakeBackend backend;
        backend.caps.enforced = IsolationPolicy::pitBullDefault().required;
        WorkloadSupervisor supervisor(backend);

        const auto singleWrite =
            broker.authorizePath(
                sandboxRoot,
                FilesystemAccess::Write);
        TRILLION_TEST_CHECK(singleWrite.path.valid());
        TRILLION_TEST_CHECK(
            singleWrite.path.scope() ==
            BrokeredPathScope::SingleOperation);

        WorkloadSpec insufficientScope;
        insufficientScope.workloadId = "partner.renderer";
        insufficientScope.executable = "/sandbox/adapter";
        insufficientScope.sandboxRoot = singleWrite.path;

        const auto result = supervisor.launch(
            insufficientScope,
            IsolationPolicy::pitBullDefault());

        TRILLION_TEST_CHECK(
            result.status == LaunchStatus::RejectedInvalidWorkload);
        TRILLION_TEST_CHECK(!backend.launched);
    }

    fs::remove_all(base, error);
    TRILLION_TEST_CHECK(!error);

    return 0;
}
