#include <iostream>
#include <string>
#include <cassert>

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

// Main function to read input, calculate factorial, and print trailing zeros
int main() {
    while (true) {
        std::string input;
        std::getline(std::cin, input);
        if (input.empty()) break;

        size_t pos = input.find(' ');
        if (pos == std::string::npos) {
            std::cerr << "Invalid input format" << std::endl;
            continue;
        }

        int base = std::stoi(input.substr(0, pos));
        std::string numStr = input.substr(pos + 1);

        // Convert string to long long
        long long num = 0;
        for (char c : numStr) {
            if (c >= 'A' && c <= 'F') {
                num = num * base + (c - 'A' + 10);
            } else {
                num = num * base + (c - '0');
            }
        }

        // Calculate factorial and count trailing zeros
        long long fact = factorial(num);
        int trailingZeros = countTrailingZeros(fact, base);

        // Output the result
        std::cout << trailingZeros << std::endl;
    }

    return 0;
}
