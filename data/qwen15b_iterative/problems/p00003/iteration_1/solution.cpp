#include <iostream>
#include <algorithm> // For std::sort

bool isRightTriangle(int a, int b, int c) {
    // Sort the sides to ensure the largest side is last
    std::sort(&a, &c);
    
    // Check the Pythagorean theorem
    return std::pow(a, 2) + std::pow(b, 2) == std::pow(c, 2);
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
