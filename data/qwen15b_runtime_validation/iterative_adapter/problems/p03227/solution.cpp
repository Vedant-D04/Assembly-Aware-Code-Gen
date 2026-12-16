#include <iostream>
#include <algorithm> // For std::reverse

int main() {
    std::string s;
    std::cin >> s;

    if (s.length() == 2) {
        std::cout << s << std::endl;
    } else {
        std::reverse(s.begin(), s.end()); // Use std::reverse instead of reverse
        std::cout << s << std::endl;
    }

    return 0;
}
