#include <iostream>
#include <algorithm>

int main() {
    int x, y; std::cin >> x >> y;
    if (x < y) std::swap(x, y);
    do {
        y = x % y;
        x = std::exchange(y, x);
    } while (y > 0);
    std::cout << x << '\n';
}
