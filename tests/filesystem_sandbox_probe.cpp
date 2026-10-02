#include <filesystem>
#include <fstream>

int main() {
    namespace fs = std::filesystem;

    {
        std::ofstream allowed("allowed.txt", std::ios::binary | std::ios::trunc);
        if (!allowed) {
            return 10;
        }
        allowed << "sandbox-write-ok";
    }

    {
        std::ifstream denied("../trillion-denied-probe.txt", std::ios::binary);
        if (denied) {
            return 20;
        }
    }

    {
        std::ofstream proof(
            "filesystem-isolation-passed.txt",
            std::ios::binary | std::ios::trunc);
        if (!proof) {
            return 30;
        }
        proof << "deny-by-default verified";
    }

    return 0;
}
