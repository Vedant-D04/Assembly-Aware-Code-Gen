#include <iostream>
#include <string>

int main() {
    std::string s;
    std::cin >> s;
    
    // Replace the commas with spaces
    for (char& c : s) {
        if (c == ',') {
            c = ' ';
        }
    }
    
    std::cout << s << std::endl;
    return 0;
}
