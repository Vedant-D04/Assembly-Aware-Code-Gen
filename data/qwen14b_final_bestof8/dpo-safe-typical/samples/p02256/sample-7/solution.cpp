#include <iostream>
#include <algorithm>

int main() {
    int x, y; std::cin >> x >> y;
    if (x < y) std::swap(x, y);
    while (y > 0) {
        while (x >= y) x -= y;
        std::swap(x, y);
    }
    std::cout << x << '\n';
}
