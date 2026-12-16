#include <iostream>
#include <string>
#include <algorithm>

int main() {
    std::string S;
    std::cin >> S;

    int maxLength = 0;
    for (size_t start = 0; start < S.length(); ++start) {
        int currentLength = 0;
        for (size_t end = start; end < S.length(); ++end) {
            if (S[end] == 'A' || S[end] == 'C' || S[end] == 'G' || S[end] == 'T') {
                ++currentLength;
                maxLength = std::max(maxLength, currentLength);
            } else {
                break;
            }
        }
    }

    std::cout << maxLength << std::endl;
    return 0;
}
