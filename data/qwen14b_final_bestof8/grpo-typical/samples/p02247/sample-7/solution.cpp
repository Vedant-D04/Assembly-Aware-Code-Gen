#include <iostream>
#include <string_view>
#include <algorithm>

int main() {
    std::string text, pattern;
    std::cin >> text >> pattern;
    
    if (text.length() < pattern.length()) return 0;
    
    for (size_t i = 0; i <= text.length() - pattern.length(); ++i) {
        if (std::equal(pattern.begin(), pattern.end(), text.begin() + i)) {
            std::cout << i << '\n';
        }
    }
}
