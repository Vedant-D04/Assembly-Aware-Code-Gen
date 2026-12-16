#include <iostream>
#include <string>

int main() {
    char s[20];
    std::cin.getline(s, 20);
    s[5] = ' ';
    s[13] = ' ';
    std::cout << s << '\n';
}
