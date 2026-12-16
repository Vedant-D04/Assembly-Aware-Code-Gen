#include <iostream>
#include <algorithm>

int main() {
    int N;
    std::cin >> N;
    while (N--) {
        int a, b, c;
        std::cin >> a >> b >> c;
        if (a > b) std::swap(a, b);
        if (b > c) std::swap(b, c);
        if (a > b) std::swap(a, b);
        std::cout << (a * a + b * b == c * c ? "YES\n" : "NO\n");
    }
    return 0;
}
