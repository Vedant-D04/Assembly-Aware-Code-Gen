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

    // Calculate the maximum possible value of F(A,B)
    int maxF = std::ceil(std::log10(N / minFactor));

    // Print the result
    std::cout << maxF << std::endl;

    return 0;
}
