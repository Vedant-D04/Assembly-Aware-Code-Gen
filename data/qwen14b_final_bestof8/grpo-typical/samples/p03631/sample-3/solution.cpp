#include <iostream>

int main() {
    int n;
    std::cin >> n;

    // Extract digits
    int hundreds = n / 100;
    int tens = (n / 10) % 10;
    int units = n % 10;

    // Check if the number is a palindrome
    if (hundreds == units) {
        std::cout << "Yes\n";
    } else {
        std::cout << "No\n";
    }

    return 0;
}
