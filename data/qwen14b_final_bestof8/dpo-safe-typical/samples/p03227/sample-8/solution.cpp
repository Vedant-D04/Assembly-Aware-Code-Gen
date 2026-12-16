#include <iostream>
#include <string>

int main() {
    std::string str;
    std::cin >> str;

    if (str.length() == 2) {
        std::cout << str << '\n';
    } else {
        std::cout << str[2] << str[1] << str[0] << '\n';
    }

    return 0;
}
