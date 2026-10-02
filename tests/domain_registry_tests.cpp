#include "DomainRegistry.hpp"
#include "TestSupport.hpp"

#include <cstdint>
#include <string_view>
#include <unordered_set>

int main() {
    const auto domains = trillion::domains::allDomains();
    TRILLION_TEST_CHECK(domains.size() == 93);

    std::unordered_set<std::uint16_t> ids;
    std::unordered_set<std::string_view> slugs;

    for (std::size_t index = 0; index < domains.size(); ++index) {
        const auto& domain = domains[index];
        TRILLION_TEST_CHECK(domain.id == index + 1);
        TRILLION_TEST_CHECK(!domain.name.empty());
        TRILLION_TEST_CHECK(!domain.slug.empty());
        TRILLION_TEST_CHECK(domain.maturity == trillion::domains::DomainMaturity::Scaffolded);
        TRILLION_TEST_CHECK(ids.insert(domain.id).second);
        TRILLION_TEST_CHECK(slugs.insert(domain.slug).second);
    }

    TRILLION_TEST_CHECK(trillion::domains::findDomain(1) != nullptr);
    TRILLION_TEST_CHECK(trillion::domains::findDomain(93) != nullptr);
    TRILLION_TEST_CHECK(trillion::domains::findDomain(94) == nullptr);
    TRILLION_TEST_CHECK(trillion::domains::findDomain("core_runtime") != nullptr);
    TRILLION_TEST_CHECK(trillion::domains::findDomain("not_a_domain") == nullptr);

    return 0;
}
