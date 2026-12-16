#include <iostream>
#include <string>

int main() {
    std::string str;
    std::cin >> str;
    
    if (str.length() == 3) {
        std::cout << str[2] << str[1] << str[0];
    } else {
        std::cout << str;
    }
    std::cout << '\n';
    
    return 0;
}
