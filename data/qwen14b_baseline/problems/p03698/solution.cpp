#include <iostream>
#include <string>
#include <unordered_set>

int main() {
    std::string S;
    std::cin >> S;

    std::unordered_set<char> charSet;
    for (char c : S) {
        if (charSet.find(c) != charSet.end()) {
            std::cout << "no" << std::endl;
            return 0;
        }
        charSet.insert(c);
    }

    std::cout << "yes" << std::endl;
    return 0;
}
