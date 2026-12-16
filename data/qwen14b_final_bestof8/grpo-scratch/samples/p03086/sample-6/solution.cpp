#include <iostream>
#include <string>
#include <algorithm>

bool isValidChar(char c) {
    return c == 'A' || c == 'C' || c == 'G' || c == 'T';
}

int longestACGTSubstring(const std::string& S) {
    int maxLength = 0;
    int currentLength = 0;

    for (char c : S) {
        if (isValidChar(c)) {
            currentLength++;
            maxLength = std::max(maxLength, currentLength);
        } else {
            currentLength = 0;
        }
    }

    return maxLength;
}

int main() {
    std::string S;
    std::cin >> S;
    std::cout << longestACGTSubstring(S) << std::endl;
    return 0;
}
