#include <iostream>
#include <string>

int main() {
    char s[20];
    std::cin.read(s, 19);
    s[5] = ' ';
    s[13] = ' ';
    s[19] = '\n';
    std::cout.write(s, 20);
}
