#include <iostream>
#include <string>
#include <cmath>

int convert_to_decimal(const std::string& str, int base) {
    int result = 0;
    for (char c : str) {
        if (c >= '0' && c <= '9') {
            result = result * base + (c - '0');
        } else {
            result = result * base + (c - 'A' + 10);
        }
    }
    return result;
}

int count_trailing_zeros(int n, int m) {
    int count = 0;
    for (int i = n; i <= m; i *= n) {
        count += m / i;
    }
    return count;
}

int main() {
    int N, M;
    while (std::cin >> N >> M) {
        if (N == 0 && M == 0) break;
        std::string M_str;
        std::cin >> M_str;
        M = convert_to_decimal(M_str, N);
        int trailing_zeros = count_trailing_zeros(N, M);
        std::cout << trailing_zeros << std::endl;
    }
    return 0;
}
