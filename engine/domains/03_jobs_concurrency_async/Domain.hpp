#pragma once

#include "../DomainDescriptor.hpp"

namespace trillion::domains::jobs_concurrency_async {

inline constexpr DomainDescriptor descriptor{
    3,
    "Jobs / Concurrency / Async Systems",
    "jobs_concurrency_async",
    DomainMaturity::Scaffolded
};

} // namespace trillion::domains::jobs_concurrency_async
