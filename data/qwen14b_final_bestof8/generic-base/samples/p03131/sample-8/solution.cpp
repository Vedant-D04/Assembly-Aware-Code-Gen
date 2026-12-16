#include <iostream>
#include <algorithm>

int main() {
    long long K, A, B;
    std::cin >> K >> A >> B;

    if (A >= B) {
        std::cout << K + 1 << std::endl;
        return 0;
    }

    long long x = (K + 1) / (B + 1);
    long long y = (K + 1) % (B + 1);

    long long max_biscuits = x * B + y;
    if (y > 0 && y <= A) {
        max_biscuits = std::max(max_biscuits, x * B + y - A + B);
    }

    std::cout << max_biscuits << std::endl;
    return 0;
}
