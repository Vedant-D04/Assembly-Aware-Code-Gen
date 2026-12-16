#include <iostream>
#include <string>

int main() {
    std::string input;
    while (std::getline(std::cin, input)) {
        if (input == "#") break;
        int n = input.size();
        int violations = 0;
        for (int i = 1; i < n; ++i) {
            if (input[i] == input[i-1]) {
                ++violations;
            }
        }
        std::cout << violations << '\n';
    }
    return 0;
}
