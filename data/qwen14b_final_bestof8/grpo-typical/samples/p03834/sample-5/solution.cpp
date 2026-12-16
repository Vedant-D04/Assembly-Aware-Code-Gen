#include <iostream>
#include <string>

int main() {
    std::string s(19, ' ');
    std::cin >> s;
    s[5] = ' ';
    s[13] = ' ';
    std::cout << s << '\n';
    return 0;
}
