#include <iostream>
#include <algorithm>

int main() {
    long long K, A, B;
    std::cin >> K >> A >> B;

    if (A >= B) {
        // If exchanging biscuits for yen is not beneficial, just hit the pocket K times
        std::cout << K << std::endl;
        return 0;
    }

    // Calculate the maximum number of biscuits
    long long max_biscuits = 0;
    for (long long i = 0; i <= K; ++i) {
        long long biscuits = i + (K - i) / A * B;
        max_biscuits = std::max(max_biscuits, biscuits);
    }

    std::cout << max_biscuits << std::endl;
    return 0;
}
