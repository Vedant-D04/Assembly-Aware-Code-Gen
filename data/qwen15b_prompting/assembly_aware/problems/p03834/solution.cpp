#include <iostream>
#include <string>

int main() {
    std::string s;
    std::cin >> s;

    // Replace commas with spaces
    for (size_t i = 5; i < s.size(); i += 4) {
        s[i] = ' ';
    }

    std::cout << s << std::endl;

    return 0;
}
