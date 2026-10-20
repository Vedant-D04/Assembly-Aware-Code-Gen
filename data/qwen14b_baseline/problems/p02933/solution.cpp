#include <iostream>
#include <string>

int main() {
    int a;
    std::string s;
    
    // Read the integer a
    std::cin >> a;
    
    // Read the string s
    std::cin >> s;
    
    // Check if a is not less than 3200
    if (a >= 3200) {
        std::cout << s << std::endl;
    } else {
        std::cout << "red" << std::endl;
    }
    
    return 0;
}
