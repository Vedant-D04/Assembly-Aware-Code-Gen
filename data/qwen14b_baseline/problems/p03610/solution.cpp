#include <iostream>
#include <string>

int main() {
    std::string s;
    std::cin >> s;
    
    std::string result;
    for (size_t i = 0; i < s.length(); ++i) {
        if ((i + 1) % 2 != 0) { // Check if the position is odd (1-based index)
            result += s[i];
        }
    }
    
    std::cout << result << std::endl;
    return 0;
}
