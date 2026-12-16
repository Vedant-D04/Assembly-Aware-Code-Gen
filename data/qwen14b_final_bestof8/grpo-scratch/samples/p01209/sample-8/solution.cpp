#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

int baseNToDecimal(const std::string& str, int base) {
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

int countTrailingZeros(int num, int base) {
    int count = 0;
    int factor = base;
    while (num >= factor) {
        count += num / factor;
        factor *= base;
    }
    return count;
}

int main() {
    int N, M;
    std::string M_str;
    
    while (std::cin >> N >> M_str) {
        if (N == 0 && M_str == "0") break;
        
        M = baseNToDecimal(M_str, N);
        int trailingZeros = countTrailingZeros(M, N);
        std::cout << trailingZeros << std::endl;
    }
    
    return 0;
}
