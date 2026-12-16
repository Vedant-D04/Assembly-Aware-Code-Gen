#include <iostream>
#include <string>
#include <algorithm>

int main() {
    std::string S;
    std::cin >> S;
    
    int maxLength = 0;
    
    for (int i = 0; i < S.length(); ++i) {
        int currentLength = 0;
        for (int j = i; j < S.length(); ++j) {
            if (S[j] == 'A' || S[j] == 'C' || S[j] == 'G' || S[j] == 'T') {
                currentLength++;
                maxLength = std::max(maxLength, currentLength);
            } else {
                break;
            }
        }
    }
    
    std::cout << maxLength << std::endl;
    
    return 0;
}
