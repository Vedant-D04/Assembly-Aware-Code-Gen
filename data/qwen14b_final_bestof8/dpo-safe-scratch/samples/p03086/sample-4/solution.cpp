#include <iostream>
#include <string>
#include <algorithm>

bool isACGT(char c) {
    return c == 'A' || c == 'C' || c == 'G' || c == 'T';
}

int main() {
    std::string S;
    std::cin >> S;

    int maxLength = 0;
    for (size_t i = 0; i < S.length(); ++i) {
        if (isACGT(S[i])) {
            int currentLength = 0;
            for (size_t j = i; j < S.length(); ++j) {
                if (isACGT(S[j])) {
                    ++currentLength;
                } else {
                    break;
                }
            }
            maxLength = std::max(maxLength, currentLength);
        }
    }

    std::cout << maxLength << std::endl;

    return 0;
}
