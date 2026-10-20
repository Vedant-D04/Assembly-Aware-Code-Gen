#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <cctype>

int main() {
    std::string input;
    std::vector<int> letter_count(26, 0);

    // Read input until EOF
    while (std::getline(std::cin, input)) {
        for (char ch : input) {
            if (std::isalpha(ch)) {
                char lower_ch = std::tolower(ch);
                letter_count[lower_ch - 'a']++;
            }
        }
    }

    // Output the count of each letter
    for (char ch = 'a'; ch <= 'z'; ++ch) {
        std::cout << ch << " : " << letter_count[ch - 'a'] << std::endl;
    }

    return 0;
}
