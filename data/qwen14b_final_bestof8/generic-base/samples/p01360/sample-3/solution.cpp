#include <iostream>
#include <string>

int main() {
    std::string input;
    while (std::getline(std::cin, input)) {
        if (input == "#") break;
        
        int n = input.size();
        int violations = 0;
        
        for (int i = 0; i < n - 1; ++i) {
            if (input[i] % 2 == input[i + 1] % 2) {
                ++violations;
            }
        }
        
        std::cout << violations << '\n';
    }
    
    return 0;
}
