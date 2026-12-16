#include <iostream>
#include <algorithm>

int main() {
    int n;
    std::cin >> n;
    while (n--) {
        int a, b, c;
        std::cin >> a >> b >> c;
        int x = a * a, y = b * b, z = c * c;
        std::cout << ((x + y == z || x + z == y || y + z == x) ? "YES\n" : "NO\n");
    }
    return 0;
}
