#include <iostream>
#include <string>
#include <algorithm>

int main() {
    std::string S;
    std::cin >> S;
    int maxLength = 0;
    for (size_t i = 0; i < S.length(); ++i) {
        int currentLength = 0;
        for (size_t j = i; j < S.length(); ++j) {
            if (S[j] == 'A' || S[j] == 'C' || S[j] == 'G' || S[j] == 'T') {
                ++currentLength;
            } else {
                break;
            }
            maxLength = std::max(maxLength, currentLength);
        }
    }
    std::cout << maxLength << std::endl;
    return 0;
}
