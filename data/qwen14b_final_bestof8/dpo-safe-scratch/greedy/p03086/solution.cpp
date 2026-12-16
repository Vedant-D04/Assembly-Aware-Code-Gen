#include <iostream>
#include <string>
#include <algorithm>

int main() {
    std::string S;
    std::cin >> S;

    int maxLength = 0;
    for (size_t i = 0; i < S.length(); ++i) {
        for (size_t j = i; j < S.length(); ++j) {
            bool isValid = true;
            for (size_t k = i; k <= j; ++k) {
                if (S[k] != 'A' && S[k] != 'C' && S[k] != 'G' && S[k] != 'T') {
                    isValid = false;
                    break;
                }
            }
            if (isValid) {
                maxLength = std::max(maxLength, static_cast<int>(j - i + 1));
            }
        }
    }

    std::cout << maxLength << std::endl;
    return 0;
}
