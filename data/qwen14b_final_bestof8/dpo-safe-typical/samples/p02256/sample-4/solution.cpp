#include <iostream>

int main() {
    int x, y;
    std::cin >> x >> y;
    if (x < y) std::swap(x, y);
    while (y > 0) {
        x %= y;
        std::swap(x, y);
    }
    std::cout << x << '\n';
}
