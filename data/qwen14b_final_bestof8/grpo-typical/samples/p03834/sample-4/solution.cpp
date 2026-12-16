#include <iostream>
#include <string>

int main() {
    std::string s;
    std::getline(std::cin, s);
    s[5] = ' ';
    s[13] = ' ';
    std::cout << s << '\n';
}
