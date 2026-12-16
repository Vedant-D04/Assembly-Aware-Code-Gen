#include <iostream>
#include <cmath>
#include <string>

int main() {
    long long N;
    std::cin >> N;

    // Function to calculate the number of digits in a number
    auto numDigits = [](long long x) {
        return static_cast<int>(std::log10(x)) + 1;
    };

    int minF = 10; // Initialize with a large number

    // Iterate over possible values of A
    for (long long A = 1; A * A <= N; ++A) {
        if (N % A == 0) {
            long long B = N / A;
            int currentF = std::max(numDigits(A), numDigits(B));
            minF = std::min(minF, currentF);
        }
    }

    std::cout << minF << std::endl;
    return 0;
}
