#include <iostream>
#include <cmath>

int main() {
    int N;
    std::cin >> N;

    // Find the smallest factor of N
    int minFactor = 2;
    while (N % minFactor == 0) {
        minFactor++;
    }

    // The maximum possible value of F(A,B) is the number of digits in N divided by the smallest factor
    int maxDigits = std::log10(N) + 1;
    int minFAB = maxDigits / minFactor;

    // Check if there exists a pair (A,B) such that F(A,B) = minFAB
    bool found = false;
    for (int i = 1; i <= sqrt(N); ++i) {
        if (N % i == 0) {
            int j = N / i;
            if (std::log10(i) + 1 >= minFAB && std::log10(j) + 1 >= minFAB) {
                found = true;
                break;
            }
        }
    }

    if (found) {
        std::cout << minFAB << std::endl;
    } else {
        std::cout << -1 << std::endl;
    }

    return 0;
}
