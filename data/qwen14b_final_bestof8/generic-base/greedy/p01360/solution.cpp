#include <iostream>
#include <string>

int main() {
    std::string input;
    while (std::getline(std::cin, input)) {
        if (input == "#") break;
        int n = input.size();
        int violations = 0;
        char prev = '0';
        for (int i = 0; i < n; ++i) {
            if (input[i] == prev) {
                ++violations;
                prev = '0'; // Reset previous to avoid consecutive violations
            } else {
                prev = input[i];
            }
        }
        std::cout << violations << '\n';
    }
    return 0;
}
