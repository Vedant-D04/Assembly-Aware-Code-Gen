#include <iostream>
#include <cstring>

int main() {
    std::string T, P;
    std::cin >> T >> P;
    if (T.size() < P.size()) return 0;

    const char* t = T.c_str();
    const char* p = P.c_str();
    size_t t_len = T.size();
    size_t p_len = P.size();

    for (size_t i = 0; i <= t_len - p_len; ++i) {
        bool isMatch = true;
        for (size_t j = 0; j < p_len; ++j) {
            if (t[i + j] != p[j]) {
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
