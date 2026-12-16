#include <iostream>
#include <string>

int main() {
    std::string T, P;
    std::cin >> T >> P;

    if (P.empty()) {
        for (size_t i = 0; i <= T.length(); ++i) {
            std::cout << i << '\n';
        }
        return 0;
    }

    size_t pos = T.find(P);
    while (pos != std::string::npos) {
        std::cout << pos << '\n';
        pos = T.find(P, pos + 1);
    }

    return 0;
}
