#include <iostream>
#include <string>
#include <vector>

int digitValue(char c) {
    return c >= '0' && c <= '9' ? c - '0' : c - 'A' + 10;
}

int main() {
    int N, M;
    std::string M_str;
    while (std::cin >> N >> M_str && !(N == 0 && M_str == "0")) {
        int M = 0;
        for (char c : M_str) {
            M = M * N + digitValue(c);
        }
        int trailingZeros = 0;
        for (int i = N; i <= M; i *= N) {
            for (int j = i; j > 0; j /= N) {
                if (j % N != 0) break;
                ++trailingZeros;
            }
        }
        std::cout << trailingZeros << '\n';
    }
    return 0;
}
