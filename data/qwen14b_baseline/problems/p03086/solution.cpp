#include <iostream>
#include <string>
#include <algorithm>

int main() {
    std::string S;
    std::cin >> S;

    int maxLength = 0;
    int currentLength = 0;

    for (char c : S) {
        if (c == 'A' || c == 'C' || c == 'G' || c == 'T') {
            currentLength++;
            maxLength = std::max(maxLength, currentLength);
        } else {
            currentLength = 0;
        }
    }

    std::cout << maxLength << std::endl;
    return 0;
}
