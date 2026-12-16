#include <iostream>
#include <algorithm>

int main() {
    int N;
    std::cin >> N;

    while (N--) {
        int a, b, c;
        std::cin >> a >> b >> c;
        
        // Ensure a <= b <= c
        if (a > b) std::swap(a, b);
        if (b > c) std::swap(b, c);
        if (a > b) std::swap(a, b);

        // Check Pythagorean theorem: a^2 + b^2 = c^2
        if (a * a + b * b == c * c) {
            std::cout << "YES\n";
        } else {
            std::cout << "NO\n";
        }
    }

    return 0;
}
