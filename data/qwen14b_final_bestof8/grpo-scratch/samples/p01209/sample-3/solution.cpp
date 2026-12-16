#include <iostream>
#include <string>
#include <algorithm>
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
    while (std::cin >> N >> M) {
        if (N == 0 && M == 0) break;
        
        std::string M_str;
        std::cin >> M_str;
        M = convertToDecimal(M_str, N);
        
        int trailingZeros = countTrailingZeros(N, M);
        std::cout << trailingZeros << std::endl;
    }
    return 0;
}
