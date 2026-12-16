#include <iostream>
#include <string>

int main() {
    std::string T, P;
    std::getline(std::cin, T);
    std::getline(std::cin, P);

    if (P.empty()) {
        for (size_t i = 0; i <= T.size(); ++i) {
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
