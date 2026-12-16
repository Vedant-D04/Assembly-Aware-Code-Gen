#include <iostream>
#include <string>
#include <vector>
#include <cmath>

int convertToDecimal(const std::string& num, int base) {
    int result = 0;
    for (char c : num) {
        if (c >= '0' && c <= '9') {
            result = result * base + (c - '0');
        } else {
            result = result * base + (c - 'A' + 10);
        }
    }
    return result;
}

int countTrailingZeros(int n, int m) {
    int count = 0;
    for (int i = n; i <= m; i *= n) {
        count += m / i;
    }
    return count;
}

int main() {
    int N, M;
    std::string M_str;
    while (std::cin >> N >> M_str) {
        if (N == 0 && M_str == "0") break;
        M = convertToDecimal(M_str, N);
        std::cout << countTrailingZeros(N, M) << std::endl;
    }
    return 0;
}
