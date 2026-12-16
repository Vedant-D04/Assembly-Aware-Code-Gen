#include <iostream>
#include <string>

int main() {
    std::string s;
    std::cin >> s;

    int n = s.size();
    if (n % 2 == 0) {
        std::cout << "First" << std::endl;
    } else {
        std::cout << "Second" << std::endl;
    }

    return 0;
}
