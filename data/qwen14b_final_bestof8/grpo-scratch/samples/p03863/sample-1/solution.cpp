#include <iostream>
#include <string>

int main() {
    std::string s;
    std::cin >> s;

    int n = s.length();
    bool canRemove = false;

    // Check if there is any character that can be removed
    for (int i = 1; i < n - 1; ++i) {
        if (s[i] != s[i - 1] && s[i] != s[i + 1]) {
            canRemove = true;
            break;
        }
    }

    // If no character can be removed, the first player loses
    if (!canRemove) {
        std::cout << "Second" << std::endl;
    } else {
        // If the length of the string is even, the second player wins
        // Otherwise, the first player wins
        if (n % 2 == 0) {
            std::cout << "Second" << std::endl;
        } else {
            std::cout << "First" << std::endl;
        }
    }

    return 0;
}
