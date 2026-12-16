#include <iostream>
#include <string>
#include <algorithm>

bool isACGT(char c) {
    return c == 'A' || c == 'C' || c == 'G' || c == 'T';
}

int longestACGTSubstring(const std::string& s) {
    int maxLength = 0;
    int currentLength = 0;

    for (char c : s) {
        if (isACGT(c)) {
            currentLength++;
            maxLength = std::max(maxLength, currentLength);
        } else {
            currentLength = 0;
        }
    }

    return maxLength;
}

int main() {
    std::string s;
    std::cin >> s;
    std::cout << longestACGTSubstring(s) << std::endl;
    return 0;
}
