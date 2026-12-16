#include <iostream>
#include <algorithm>

int main() {
    long long K, A, B;
    std::cin >> K >> A >> B;

    // If exchanging biscuits for yen and then back to biscuits is not beneficial,
    // then the best strategy is just to hit the pocket K times.
    if (B <= A + 1) {
        std::cout << K + 1 << std::endl;
        return 0;
    }

    // Otherwise, we can maximize the number of biscuits by:
    // 1. Exchanging A biscuits for 1 yen as many times as possible.
    // 2. Using the remaining biscuits to hit the pocket.
    // 3. Exchanging the yen back to biscuits.

    // Calculate the maximum number of times we can exchange A biscuits for 1 yen.
    long long exchanges = K / A;
    long long remaining_biscuits = K % A;

    // Calculate the number of biscuits after exchanging.
    long long biscuits_after_exchanges = exchanges * B;

    // Add the remaining biscuits after exchanges.
    biscuits_after_exchanges += remaining_biscuits;

    // Output the result.
    std::cout << biscuits_after_exchanges + 1 << std::endl;

    return 0;
}
