#include <iostream>
#include <string>

int main() {
    std::string s;
    std::cin >> s;
    
    // Directly replace commas with spaces
    s[5] = ' ';
    s[13] = ' ';
    
    // Directly print the modified string
    std::cout << s << '\n';
    
    return 0;
}
