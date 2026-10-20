#include <iostream>
#include <string>

int main() {
    std::string line;
    while (std::getline(std::cin, line)) {
        if (line == "0") break;
        int sum = 0;
        for (char c : line) {
            sum += c - '0';
        }
        std::cout << sum << std::endl;
    }
    return 0;
}
