#include <iostream>

int main() {
    int a, b, c, d, e, k;
    std::cin >> a >> b >> c >> d >> e >> k;

    // Check pairwise distances
    if (b - a > k || c - b > k || d - c > k || e - d > k || e - a > k) {
        std::cout << ":(";
    } else {
        std::cout << "Yay!";
    }

    return 0;
}
