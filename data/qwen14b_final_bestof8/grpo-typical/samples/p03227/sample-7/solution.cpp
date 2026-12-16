#include <iostream>

int main() {
    char str[4]; // Fixed-size array to hold the input string
    std::cin >> str;

    if (str[2] == '\0') { // Check if the string length is 2
        std::cout << str << '\n';
    } else { // The string length is 3
        std::cout << str[2] << str[1] << str[0] << '\n';
    }

    return 0;
}
