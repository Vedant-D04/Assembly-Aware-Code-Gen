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
    int currentLength = 0;
    
    for (char c : S) {
        if (isACGT(c)) {
            currentLength++;
            maxLength = std::max(maxLength, currentLength);
        } else {
            currentLength = 0;
        }
    }
    
    std::cout << maxLength << std::endl;
    
    return 0;
}
