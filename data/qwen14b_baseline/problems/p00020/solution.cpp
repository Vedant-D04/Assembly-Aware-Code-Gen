#include <iostream>
#include <string>
#include <cctype>

int main() {
    std::string text;
    std::getline(std::cin, text);

    for (char& c : text) {
        if (std::islower(c)) {
            c = std::toupper(c);
        }
    }

    std::cout << text << std::endl;
    return 0;
}
