#include <iostream>
#include <string>

int main() {
    std::string s;
    std::cin >> s;

    int n = s.length();
    int count = 0;

    // Check if the string is already a palindrome
    bool is_palindrome = true;
    for (int i = 0; i < n / 2; ++i) {
        if (s[i] != s[n - i - 1]) {
            is_palindrome = false;
            break;
        }
    }

    if (is_palindrome) {
        std::cout << 0 << std::endl;
        return 0;
    }

    // Count the number of mismatches
    for (int i = 0; i < n / 2; ++i) {
        if (s[i] != s[n - i - 1]) {
            count++;
        }
    }

    std::cout << count << std::endl;

    return 0;
}
