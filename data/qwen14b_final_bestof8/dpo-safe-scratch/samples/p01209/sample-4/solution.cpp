#include <iostream>
#include <string>
#include <vector>
#include <cmath>

int charToDigit(char c) {
    if (c >= '0' && c <= '9') return c - '0';
    return c - 'A' + 10;
}

std::vector<int> convertBaseNToDecimal(const std::string& str, int base) {
    std::vector<int> digits;
    for (char c : str) {
        digits.push_back(charToDigit(c));
    }
    std::reverse(digits.begin(), digits.end());
    return digits;
}

long long power(int base, int exp) {
    long long result = 1;
    while (exp > 0) {
        if (exp % 2 == 1) {
            result *= base;
        }
        base *= base;
        exp /= 2;
    }
    return result;
}

int countTrailingZeros(long long num, int base) {
    int count = 0;
    while (num % base == 0) {
        num /= base;
        count++;
    }
    return count;
}

int main() {
    int N, M_base;
    std::string M_str;
    
    while (std::cin >> N >> M_str) {
        if (N == 0 && M_str == "0") break;
        
        std::vector<int> M_digits = convertBaseNToDecimal(M_str, N);
        long long M_decimal = 0;
        for (size_t i = 0; i < M_digits.size(); ++i) {
            M_decimal += static_cast<long long>(M_digits[i]) * power(N, i);
        }
        
        long long factorial = 1;
        int trailingZeros = 0;
        
        for (long long i = 2; i <= M_decimal; ++i) {
            factorial *= i;
            while (factorial % N == 0) {
                factorial /= N;
                trailingZeros++;
            }
        }
        
        std::cout << trailingZeros << std::endl;
    }
    
    return 0;
}
