#include <iostream>

int main() {
    int n;
    std::cin >> n;

    // Extract digits
    int d1 = (n / 1000) & 15;
    int d2 = (n / 100) & 15;
    int d3 = (n / 10) & 15;
    int d4 = n & 15;

    // Check for three or more consecutive identical digits
    if ((d1 == d2 && d2 == d3) || (d2 == d3 && d3 == d4)) {
        std::cout << "Yes\n";
    } else {
        std::cout << "No\n";
    }

    return 0;
}
