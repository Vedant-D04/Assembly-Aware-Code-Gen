#include <iostream>

int main() {
    int n;
    std::cin >> n;
    
    // Extract digits
    int hundreds = n / 100;
    int ones = n % 10;
    
    // Check if the number is a palindrome
    if (hundreds == ones) {
        std::cout << "Yes\n";
    } else {
        std::cout << "No\n";
    }
    
    return 0;
}
