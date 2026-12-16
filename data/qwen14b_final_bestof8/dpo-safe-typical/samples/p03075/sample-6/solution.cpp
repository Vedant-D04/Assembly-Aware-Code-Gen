#include <iostream>

int main() {
    int a, b, c, d, e, k;
    std::cin >> a >> b >> c >> d >> e >> k;

    // Check each pair of antennas
    if ((b - a > k) || (c - a > k) || (d - a > k) || (e - a > k) ||
        (c - b > k) || (d - b > k) || (e - b > k) ||
        (d - c > k) || (e - c > k) ||
        (e - d > k)) {
        std::cout << ":(";
    } else {
        std::cout << "Yay!";
    }

    return 0;
}
