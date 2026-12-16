#include <iostream>

int main() {
    int N;
    std::cin >> N;

    // Extract digits
    int hundreds = N / 100;
    int tens = (N / 10) % 10;
    int units = N % 10;

    // Check if the number is a palindrome
    if (hundreds == units) {
        std::cout << "Yes" << std::endl;
    } else {
        std::cout << "No" << std::endl;
    }

    return 0;
}
