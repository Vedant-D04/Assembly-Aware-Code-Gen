#include <iostream>

int main() {
    int a, b, c, d, e, k;
    std::cin >> a >> b >> c >> d >> e >> k;

    if (b - a > k || c - a > k || c - b > k || d - a > k || d - b > k || d - c > k || e - a > k || e - b > k || e - c > k || e - d > k) {
        std::cout << ":(";
    } else {
        std::cout << "Yay!";
    }

    return 0;
}
