#include <iostream>
#include <string>

int main() {
    std::string T, P;
    std::getline(std::cin, T);
    std::getline(std::cin, P);

    if (P.empty()) {
        for (size_t i = 0; i <= T.length(); ++i) {
            std::cout << i << std::endl;
        }
        return 0;
    }

    for (size_t i = 0; i <= T.length() - P.length(); ++i) {
        if (T.substr(i, P.length()) == P) {
            std::cout << i << std::endl;
        }
    }

    return 0;
}
