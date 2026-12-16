#include <iostream>
#include <cmath> // For std::sqrt

bool isRightTriangle(int a, int b, int c) {
    // Ensure the largest side is last
    if (a > b && a > c) {
        std::swap(a, b);
    } else if (b > c) {
        std::swap(b, c);
    }
    
    // Check the Pythagorean theorem
    return std::abs(std::sqrt(a * a + b * b) - c) < 1e-9;
}

int main() {
    int n;
    std::cin >> n;

    while (n--) {
        int a, b, c;
        std::cin >> a >> b >> c;
        
        if (isRightTriangle(a, b, c)) {
            std::cout << "YES\n";
        } else {
            std::cout << "NO\n";
        }
    }

    return 0;
}
