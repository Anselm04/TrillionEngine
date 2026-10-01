#include "DomainRegistry.hpp"

#include <cassert>
#include <cstdint>
#include <string_view>
#include <unordered_set>

int main() {
    const auto domains = trillion::domains::allDomains();
    assert(domains.size() == 93);

    std::unordered_set<std::uint16_t> ids;
    std::unordered_set<std::string_view> slugs;

    for (std::size_t index = 0; index < domains.size(); ++index) {
        const auto& domain = domains[index];
        assert(domain.id == index + 1);
        assert(!domain.name.empty());
        assert(!domain.slug.empty());
        assert(domain.maturity == trillion::domains::DomainMaturity::Scaffolded);
        assert(ids.insert(domain.id).second);
        assert(slugs.insert(domain.slug).second);
    }

    assert(trillion::domains::findDomain(1) != nullptr);
    assert(trillion::domains::findDomain(93) != nullptr);
    assert(trillion::domains::findDomain(94) == nullptr);
    assert(trillion::domains::findDomain("core_runtime") != nullptr);
    assert(trillion::domains::findDomain("not_a_domain") == nullptr);

    return 0;
}
