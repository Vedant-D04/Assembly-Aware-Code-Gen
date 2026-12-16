#include <iostream>
#include <string>
#include <algorithm>

int main() {
    std::string S;
    std::cin >> S;

    int maxLength = 0;
    for (size_t i = 0; i < S.size(); ++i) {
        for (size_t j = i; j <= S.size(); ++j) {
            std::string subStr = S.substr(i, j - i);
            bool isValid = true;
            for (char c : subStr) {
                if (c != 'A' && c != 'C' && c != 'G' && c != 'T') {
                    isValid = false;
                    break;
                }
            }
            if (isValid) {
                maxLength = std::max(maxLength, static_cast<int>(subStr.size()));
            }
        }
    }

    std::cout << maxLength << std::endl;
    return 0;
}
