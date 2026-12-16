#include <iostream>
#include <cstring>

int main() {
    char text[1001], pattern[1001];
    std::cin >> text >> pattern;

    int textLen = std::strlen(text);
    int patternLen = std::strlen(pattern);

    if (textLen < patternLen) return 0;

    for (int i = 0; i <= textLen - patternLen; ++i) {
        bool isMatch = true;
        for (int j = 0; j < patternLen; ++j) {
            if (text[i + j] != pattern[j]) {
                isMatch = false;
                break;
            }
        }
        if (isMatch) {
            std::cout << i << '\n';
        }
    }
}
