#include <iostream>
#include <string>
#include <vector>
#include <cmath>

int charToDigit(char c) {
    if (c >= '0' && c <= '9') return c - '0';
    return c - 'A' + 10;
}

std::vector<int> convertToBase10(const std::string& num, int base) {
    std::vector<int> digits;
    for (char c : num) {
        digits.push_back(charToDigit(c));
    }
    std::vector<int> result;
    int power = 0;
    for (int i = digits.size() - 1; i >= 0; --i) {
        int current = digits[i];
        for (int j = 0; j < power; ++j) {
            current *= base;
        }
        for (size_t j = 0; j < result.size(); ++j) {
            result[j] += current;
            if (result[j] >= 10) {
                if (j + 1 == result.size()) result.push_back(0);
                result[j + 1] += result[j] / 10;
                result[j] %= 10;
            }
        }
        if (current > 0 && result.empty()) result.push_back(current % 10);
        ++power;
    }
    return result;
}

int countTrailingZeros(int n, const std::vector<int>& num) {
    int count = 0;
    while (true) {
        bool allZero = true;
        for (int i = 0; i < num.size(); ++i) {
            num[i] /= n;
            if (num[i] != 0) allZero = false;
        }
        if (allZero) break;
        ++count;
    }
    return count;
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int N, M_baseN;
    while (std::cin >> N >> M_baseN) {
        if (N == 0 && M_baseN == 0) break;

        std::string M_str;
        std::cin >> M_str;

        std::vector<int> M_base10 = convertToBase10(M_str, N);
        int trailingZeros = countTrailingZeros(N, M_base10);

        std::cout << trailingZeros << '\n';
    }

    return 0;
}
