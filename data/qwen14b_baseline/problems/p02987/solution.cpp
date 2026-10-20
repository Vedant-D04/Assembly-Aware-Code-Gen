#include <iostream>
#include <string>
#include <unordered_map>

int main() {
    std::string S;
    std::cin >> S;

    std::unordered_map<char, int> char_count;

    // Count the occurrences of each character
    for (char c : S) {
        char_count[c]++;
    }

    int unique_chars = 0;
    bool has_two_each = true;

    // Check the counts
    for (const auto& pair : char_count) {
        if (pair.second != 2) {
            has_two_each = false;
        }
        unique_chars++;
    }

    // Determine if there are exactly two unique characters, each appearing twice
    if (unique_chars == 2 && has_two_each) {
        std::cout << "Yes" << std::endl;
    } else {
        std::cout << "No" << std::endl;
    }

    return 0;
}
