#include <iostream>
#include <string>

int main() {
    std::string str;
    std::cin >> str;

    if (str.length() == 2) {
        std::cout << str << '\n';
    } else {
        std::cout.put(str[2]).put(str[1]).put(str[0]).put('\n');
    }

    return 0;
}
