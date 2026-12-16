#include <iostream>

int main() {
    int n;
    std::cin >> n;

    // Extract the hundreds digit
    int hundreds = n / 100;

    // Extract the tens digit
    int tens = (n % 100) / 10;

    // Extract the units digit
    int units = n % 10;

    // Check if the number is a palindrome
    if (hundreds == units) {
        std::cout << "Yes" << std::endl;
    } else {
        std::cout << "No" << std::endl;
    }

    return 0;
}
