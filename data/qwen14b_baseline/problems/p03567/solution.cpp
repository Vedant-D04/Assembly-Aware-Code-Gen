#include <iostream>
#include <string>

int main() {
    std::string S;
    std::cin >> S;

    // Check if "AC" is a substring of S
    if (S.find("AC") != std::string::npos) {
        std::cout << "Yes" << std::endl;
    } else {
        std::cout << "No" << std::endl;
    }

    return 0;
}
