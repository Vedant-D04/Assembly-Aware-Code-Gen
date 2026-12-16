#include <iostream>
#include <string>

int main() {
    std::string s;
    std::cin >> s;

    int n = s.length();
    bool can_takahashi_win = true;

    // Check if the string has an odd number of characters
    if (n % 2 == 1) {
        can_takahashi_win = false;
    } else {
        // Check if the string has more than two characters
        if (n > 2) {
            // Check if the first and last characters are different
            if (s[0] != s[n-1]) {
                can_takahashi_win = false;
            }
        }
    }

    if (can_takahashi_win) {
        std::cout << "First" << std::endl;
    } else {
        std::cout << "Second" << std::endl;
    }

    return 0;
}
