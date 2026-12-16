#include <iostream>
#include <algorithm>

int main() {
    long long K, A, B;
    std::cin >> K >> A >> B;

    // If B > A, we can maximize biscuits by first converting to yen and then back to biscuits
    if (B > A) {
        long long max_biscuits = K + (K / A) * (B - A);
        std::cout << max_biscuits << std::endl;
    } else {
        // If B <= A, just hit the pocket K times
        std::cout << K + 1 << std::endl;
    }

    return 0;
}
