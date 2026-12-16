#include <iostream>
#include <algorithm>

int main() {
    long long K, A, B;
    std::cin >> K >> A >> B;

    // If A <= 1, it's always better to just hit the pocket K times.
    if (A <= 1) {
        std::cout << K << std::endl;
        return 0;
    }

    // Calculate the maximum biscuits without exchanging any yen.
    long long max_biscuits = K;

    // Calculate the number of exchanges needed to maximize biscuits.
    long long exchanges = K / A;
    long long remaining_hits = K % A;

    // Calculate the biscuits after performing the exchanges.
    max_biscuits = std::max(max_biscuits, remaining_hits + exchanges * B);

    std::cout << max_biscuits << std::endl;
    return 0;
}
