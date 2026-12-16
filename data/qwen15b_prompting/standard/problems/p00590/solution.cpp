#include <iostream>
#include <vector>
#include <cmath>

// Function to check if a number is prime
bool isPrime(int num) {
    if (num <= 1) return false;
    if (num == 2) return true;
    if (num % 2 == 0) return false;

    int sqrtNum = std::sqrt(num);
    for (int i = 3; i <= sqrtNum; i += 2) {
        if (num % i == 0) return false;
    }
    return true;
}

int main() {
    int T;
    std::cin >> T;

    while (T--) {
        int N;
        std::cin >> N;

        // Counting pairs in increasing order
        int countIncreasing = 0;
        for (int i = 1; i <= N / 2; ++i) {
            if (isPrime(i) && isPrime(N - i)) {
                countIncreasing++;
            }
        }

        // Counting pairs in decreasing order
        int countDecreasing = 0;
        for (int i = N; i >= N / 2; --i) {
            if (isPrime(i) && isPrime(N - i)) {
                countDecreasing++;
            }
        }

        // Total pairs
        int totalPairs = countIncreasing + countDecreasing;

        std::cout << totalPairs << std::endl;
    }

    return 0;
}
