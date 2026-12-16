#include <iostream>
#include <string>
#include <algorithm>

int main() {
    std::string s;
    std::cin >> s;

    int n = s.length();
    int count = 0;

    // Reverse the string
    std::reverse(s.begin(), s.end());

    // Compare the original string with the reversed string
    for (int i = 0; i < n; ++i) {
        if (s[i] != s[n - i - 1]) {
            count++;
        }
    }

    std::cout << count << std::endl;

    return 0;
}
