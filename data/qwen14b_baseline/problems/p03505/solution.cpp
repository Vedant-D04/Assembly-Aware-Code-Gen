#include <iostream>
#include <cmath>

int64_t gcd(int64_t a, int64_t b) {
    while (b != 0) {
        int64_t temp = b;
        b = a % b;
        a = temp;
    }
    return a;
}

int main() {
    int64_t K, A, B;
    std::cin >> K >> A >> B;

    if (A <= B) {
        std::cout << -1 << std::endl;
        return 0;
    }

    int64_t net_increase = A - B;
    int64_t lcm = (A * B) / gcd(A, B);

    int64_t contests = (K + lcm - 1) / lcm; // Ceiling division
    if (contests % 2 == 0) {
        contests++;
    }

    std::cout << contests << std::endl;
    return 0;
}
