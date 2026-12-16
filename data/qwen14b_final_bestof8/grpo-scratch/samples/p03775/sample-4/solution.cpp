#include <iostream>
#include <cmath>

int main() {
    long long N;
    std::cin >> N;

    // Function to count the number of digits in a number
    auto numDigits = [](long long n) -> int {
        return static_cast<int>(std::log10(n)) + 1;
    };

    int minDigits = 1e9; // Initialize with a large number

    // Iterate over possible values of A
    for (long long A = 1; A * A <= N; ++A) {
        if (N % A == 0) {
            long long B = N / A;
            int digitsAB = std::max(numDigits(A), numDigits(B));
            minDigits = std::min(minDigits, digitsAB);
        }
    }

    std::cout << minDigits << std::endl;
    return 0;
}
