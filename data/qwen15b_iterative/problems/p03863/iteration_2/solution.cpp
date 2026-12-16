#include <iostream>
#include <string>

int main() {
    std::string s;
    std::cin >> s;

    // Check if the string has more than 3 characters
    if (s.length() <= 3) {
        std::cout << "First" << std::endl;
        return 0;
    }

    // Check if the string has an odd number of characters
    if (s.length() % 2 != 0) {
        std::cout << "First" << std::endl;
        return 0;
    }

    // Check if the string has an even number of characters
    if (s.length() % 2 == 0) {
        std::cout << "Second" << std::endl;
        return 0;
    }

    return 0;
}
