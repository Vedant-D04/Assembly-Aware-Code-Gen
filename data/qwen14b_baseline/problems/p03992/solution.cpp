#include <iostream>
#include <string>

int main() {
    std::string s;
    std::cin >> s;
    
    // Insert a space after the first 4 characters
    s.insert(4, " ");
    
    std::cout << s << std::endl;
    
    return 0;
}
