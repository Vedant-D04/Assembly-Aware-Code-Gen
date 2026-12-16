#include <iostream>
#include <string>

int main() {
    std::string T, P;
    std::cin >> T >> P;
    if (T.size() < P.size()) return 0;

    for (size_t i = 0; i <= T.size() - P.size(); ++i) {
        bool isMatch = true;
        for (size_t j = 0; j < P.size(); ++j) {
            if (T[i + j] != P[j]) {
                isMatch = false;
                break;
            }
        }
        if (isMatch) {
            std::cout << i << '\n';
        }
    }

    return 0;
}
