#include <iostream>

int main() {
    char str[4];
    std::cin >> str;

    if (str[2] != '\0') {
        std::cout << str[2] << str[1] << str[0] << '\n';
    } else {
        std::cout << str[0] << str[1] << '\n';
    }

    return 0;
}
