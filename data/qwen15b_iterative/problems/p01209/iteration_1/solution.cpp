#include <iostream>
#include <string>
#include <vector>

// Function to calculate factorial of a number
long long factorial(long long n) {
    long long result = 1;
    for (long long i = 2; i <= n; ++i) {
        result *= i;
    }
    return result;
}

// Function to count trailing zeros in factorial of a number in a given base
int countTrailingZeros(long long n, int base) {
    int count = 0;
    while (n >= base) {
        n /= base;
        count += n;
    }
    return count;
}

int main() {
    std::string input;
    while (std::getline(std::cin, input)) {
        if (input.empty()) break;

        size_t pos = input.find(' ');
        if (pos == std::string::npos) {
            std::cerr << "Invalid input format" << std::endl;
            continue;
        }

        int N = std::stoi(input.substr(0, pos));
        std::string M_str = input.substr(pos + 1);
        int M = 0;

        // Convert M from base N to decimal
        for (char c : M_str) {
            if (c >= 'A' && c <= 'F') {
                M = M * base + (c - 'A' + 10);
            } else {
                M = M * base + (c - '0');
            }
        }

        // Calculate factorial of M
        long long fact = factorial(M);

        // Count trailing zeros in the factorial
        int trailing_zeros = countTrailingZeros(fact, N);

        std::cout << trailing_zeros << std::endl;
    }

    return 0;
}
