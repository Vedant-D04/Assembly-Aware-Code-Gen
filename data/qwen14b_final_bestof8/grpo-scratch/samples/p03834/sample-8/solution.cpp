#include <iostream>
#include <string>

int main() {
    std::string s;
    std::cin >> s;
    
    // Replace the commas with spaces
    s[5] = ' ';
    s[13] = ' ';
    
    std::cout << s << std::endl;
    
    return 0;
}
