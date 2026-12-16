#include <iostream>
#include <string>

int main() {
    std::string input;
    while (std::getline(std::cin, input)) {
        if (input == "#") break;
        int n = input.size();
        int violations = 0;
        char last_step = ' ';
        for (int i = 0; i < n; ++i) {
            if (i % 2 == 0) { // Left foot step
                if (last_step == input[i]) {
                    ++violations;
                }
                last_step = input[i];
            } else { // Right foot step
                if (last_step == input[i]) {
                    ++violations;
                }
                last_step = input[i];
            }
        }
        std::cout << violations << std::endl;
    }
    return 0;
}
