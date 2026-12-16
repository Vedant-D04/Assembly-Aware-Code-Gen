#include <iostream>
#include <string>

int main() {
    std::string T, P;
    std::cin >> T >> P;

    if (P.empty()) {
        for (size_t i = 0; i <= T.size(); ++i) {
            std::cout << i << '\n';
        }
        return 0;
    }

    for (size_t i = 0; i <= T.size() - P.size(); ++i) {
        if (T.substr(i, P.size()) == P) {
            std::cout << i << '\n';
        }
    }

    return 0;
}
