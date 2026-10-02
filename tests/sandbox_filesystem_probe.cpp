#include <cstdlib>
#include <fstream>

int main() {
    std::ifstream forbidden("../forbidden.txt");
    std::ofstream escaped("../escaped.txt", std::ios::trunc);

    const bool secretInherited =
        std::getenv("TRILLION_TEST_SECRET") != nullptr;

    std::ofstream result("probe-result.txt", std::ios::trunc);
    if (!result) {
        return 2;
    }

    result
        << (forbidden.is_open() ? "read-escaped" : "read-denied")
        << '\n'
        << (escaped.is_open() ? "write-escaped" : "write-denied")
        << '\n'
        << (secretInherited ? "secret-inherited" : "secret-blocked")
        << '\n';

    return 0;
}
