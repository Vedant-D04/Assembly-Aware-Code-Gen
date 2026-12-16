#include <iostream>
#include <algorithm> // For std::reverse

int main() {
    std::string s;
    std::cin >> s;

    if (s.length() == 2) {
        std::cout << s << std::endl;
    } else {
        std::rotate(s.rbegin(), s.rend() - 1, s.rend()); // Rotate to reverse the string
        std::cout << s << std::endl;
    }

    return 0;
}
