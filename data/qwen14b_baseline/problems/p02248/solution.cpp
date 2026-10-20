#include <iostream>
#include <string>

void findPattern(const std::string& text, const std::string& pattern) {
    size_t pos = text.find(pattern);
    while (pos != std::string::npos) {
        std::cout << pos << std::endl;
        pos = text.find(pattern, pos + 1);
    }
}

int main() {
    std::string text, pattern;
    std::cin >> text >> pattern;
    findPattern(text, pattern);
    return 0;
}
