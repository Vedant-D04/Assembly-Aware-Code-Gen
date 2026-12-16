#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

int main() {
    std::string line;
    while (std::getline(std::cin, line)) {
        if (line == "0 0") break;

        std::istringstream iss(line);
        int N;
        std::string M;
        iss >> N >> M;

        // Convert M from base N to base 10
        long long M_base10 = 0;
        for (char c : M) {
            int digit = (c >= 'A' && c <= 'Z') ? (c - 'A' + 10) : (c - '0');
            M_base10 = M_base10 * N + digit;
        }

        // Function to count the number of trailing zeros in base N
        auto countTrailingZeros = [](long long num, int base) {
            int count = 0;
            while (num % base == 0) {
                num /= base;
                count++;
            }
            return count;
        };

        // Calculate M! in base 10
        long long factorial = 1;
        for (long long i = 2; i <= M_base10; ++i) {
            factorial *= i;
        }

        // Count trailing zeros in base N
        int trailing_zeros = countTrailingZeros(factorial, N);

        std::cout << trailing_zeros << std::endl;
    }

    return 0;
}
