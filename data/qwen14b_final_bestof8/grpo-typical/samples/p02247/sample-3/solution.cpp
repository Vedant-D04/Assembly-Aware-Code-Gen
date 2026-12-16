#include <iostream>
#include <string>

int main() {
    std::string T, P;
    std::cin >> T >> P;

    if (T.size() < P.size()) return 0;

    size_t t_len = T.size();
    size_t p_len = P.size();

    for (size_t i = 0; i <= t_len - p_len; ++i) {
        bool isMatch = true;
        for (size_t j = 0; j < p_len; ++j) {
            if (T[i + j] != P[j]) {
                isMatch = false;
                break;
            }
        }
        if (isMatch) std::cout << i << '\n';
    }

    return 0;
}
