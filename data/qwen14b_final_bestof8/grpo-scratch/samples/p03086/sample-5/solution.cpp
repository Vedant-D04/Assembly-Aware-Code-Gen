#include <iostream>
#include <string>
#include <algorithm>

int main() {
    std::string S;
    std::cin >> S;
    
    int maxLength = 0;
    for (size_t i = 0; i < S.length(); ++i) {
        for (size_t j = i; j <= S.length(); ++j) {
            std::string substring = S.substr(i, j - i);
            bool isValid = true;
            for (char c : substring) {
                if (c != 'A' && c != 'C' && c != 'G' && c != 'T') {
                    isValid = false;
                    break;
                }
            }
            if (isValid) {
                maxLength = std::max(maxLength, static_cast<int>(substring.length()));
            }
        }
    }
    
    std::cout << maxLength << std::endl;
    return 0;
}
