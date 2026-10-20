#include <iostream>
#include <string>

int main() {
    std::string s;
    std::cin >> s;

    bool foundC = false;
    bool foundF = false;

    for (char c : s) {
        if (c == 'C' && !foundC) {
            foundC = true;
        } else if (c == 'F' && foundC) {
            foundF = true;
            break;
        }
    }

    if (foundC && foundF) {
        std::cout << "Yes" << std::endl;
    } else {
        std::cout << "No" << std::endl;
    }

    return 0;
}
