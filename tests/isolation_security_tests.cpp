#include "TestSupport.hpp"
#include "trillion/security/WorkloadSupervisor.hpp"

#include <algorithm>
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
    {
        FakeBackend backend;
        backend.caps.enforced = IsolationPolicy::pitBullDefault().required;
        WorkloadSupervisor supervisor(backend);

        const auto result = supervisor.launch(
            {"partner.renderer", "/sandbox/adapter", "/sandbox/root", {}},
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
        const auto result = supervisor.launch(
            {"partner.renderer", "/sandbox/adapter", "/sandbox/root", {}},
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
            {"", "", "", {}},
            IsolationPolicy::pitBullDefault());

        TRILLION_TEST_CHECK(
            result.status == LaunchStatus::RejectedInvalidWorkload);
        TRILLION_TEST_CHECK(!backend.launched);
    }

    return 0;
}
