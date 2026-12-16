#include <iostream>
#include <string>

int main() {
    int N;
    std::cin >> N;

    // Convert the integer to a string to easily access each digit
    std::string numStr = std::to_string(N);

    // Check for three or more consecutive same digits
    if (numStr[0] == numStr[1] && numStr[1] == numStr[2]) {
        std::cout << "Yes" << std::endl;
    } else if (numStr[1] == numStr[2] && numStr[2] == numStr[3]) {
        std::cout << "Yes" << std::endl;
    } else {
        std::cout << "No" << std::endl;
    }

    return 0;
}
