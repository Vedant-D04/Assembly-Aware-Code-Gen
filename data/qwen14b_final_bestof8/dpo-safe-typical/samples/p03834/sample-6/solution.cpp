#include <iostream>
#include <string>

int main() {
    std::string s;
    std::cin >> s;
    
    // Directly modify the string without bounds checking
    s[5] = ' ';
    s[13] = ' ';
    
    std::cout << s << '\n';
}
