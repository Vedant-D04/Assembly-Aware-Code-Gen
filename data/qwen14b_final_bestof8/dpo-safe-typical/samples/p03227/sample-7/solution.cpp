#include <string>
#include <iostream>

int main() {
    std::string str;
    std::cin >> str;
    
    if (str.length() == 3) {
        std::cout << str[2] << str[1] << str[0] << '\n';
    } else {
        std::cout << str << '\n';
    }
    
    return 0;
}
