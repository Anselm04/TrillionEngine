#pragma once

#include <sstream>
#include <stdexcept>

namespace trillion::tests {

[[noreturn]] inline void fail(
    const char* expression,
    const char* file,
    int line) {
    std::ostringstream message;
    message << "Test check failed: " << expression
            << " (" << file << ':' << line << ')';
    throw std::runtime_error(message.str());
}

} // namespace trillion::tests

#define TRILLION_TEST_CHECK(expression) \
    do { \
        if (!(expression)) { \
            ::trillion::tests::fail(#expression, __FILE__, __LINE__); \
        } \
    } while (false)
