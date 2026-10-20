#include <iostream>
#include <string>
#include <vector>

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::string s;
    std::cin >> s;

    int n;
    std::cin >> n;

    std::vector<std::pair<int, int>> ops(n);
    for (int i = 0; i < n; ++i) {
        std::cin >> ops[i].first >> ops[i].second;
    }

    // Check if the string can be transformed into a palindrome
    bool can_be_palindrome = true;
    for (int i = 0; i < s.size(); ++i) {
        if (s[i] != s[s.size() - 1 - i]) {
            can_be_palindrome = false;
            break;
        }
    }

    if (!can_be_palindrome) {
        std::cout << "NO" << std::endl;
        return 0;
    }

    // Apply operations in reverse order
    for (int i = n - 1; i >= 0; --i) {
        int l = ops[i].first - 1;
        int r = ops[i].second - 1;
        while (l <= r) {
            char next_char = s[l] + 1;
            if (next_char > 'z') {
                next_char = 'a';
            }
            s[l] = next_char;
            ++l;
        }
    }

    // Check if the string is now a palindrome
    for (int i = 0; i < s.size(); ++i) {
        if (s[i] != s[s.size() - 1 - i]) {
            std::cout << "NO" << std::endl;
            return 0;
        }
    }

    std::cout << "YES" << std::endl;
    return 0;
}
