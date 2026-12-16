#include <iostream>

int main() {
    int n;
    std::cin >> n;

    // Extract digits using bitwise operations
    int d1 = n / 1000;
    int d2 = (n / 100) % 10;
    int d3 = (n / 10) % 10;
    int d4 = n % 10;

    // Check for three consecutive identical digits
    if ((d1 == d2 && d2 == d3) || (d2 == d3 && d3 == d4)) {
        std::cout << "Yes" << '\n';
    } else {
        std::cout << "No" << '\n';
    }

    return 0;
}
