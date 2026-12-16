#include <iostream>
#include <algorithm>

int main() {
    long long K, A, B;
    std::cin >> K >> A >> B;

    if (A >= B) {
        std::cout << K + 1 << '\n';
        return 0;
    }

    long long max_biscuits = 0;
    for (long long y = 0; y <= K / A; ++y) {
        long long biscuits = (K - y * A) + y * B;
        max_biscuits = std::max(max_biscuits, biscuits);
    }

    std::cout << max_biscuits << '\n';
    return 0;
}
