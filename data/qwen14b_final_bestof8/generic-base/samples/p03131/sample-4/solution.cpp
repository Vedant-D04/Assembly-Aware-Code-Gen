#include <iostream>
#include <algorithm>

int main() {
    long long K, A, B;
    std::cin >> K >> A >> B;

    if (A >= B) {
        std::cout << K + 1;
    } else {
        long long x = (K - 1) / (A + 1);
        long long y = (K - 1) % (A + 1);
        std::cout << x * (A - 1) + y + 1 + B * x;
    }

    return 0;
}
