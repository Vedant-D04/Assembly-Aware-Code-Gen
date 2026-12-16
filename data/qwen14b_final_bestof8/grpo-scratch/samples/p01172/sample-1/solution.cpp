#include <iostream>
#include <unordered_map>
#include <vector>

std::pair<int, int> findRecurringPart(int x, int y) {
    std::unordered_map<int, int> seenRemainders;
    std::vector<int> quotientDigits;
    
    int remainder = x % y;
    int nonRecurringLength = 0;
    int recurringLength = 0;
    
    while (remainder != 0) {
        if (seenRemainders.find(remainder) != seenRemainders.end()) {
            recurringLength = quotientDigits.size() - seenRemainders[remainder];
            break;
        }
        
        seenRemainders[remainder] = quotientDigits.size();
        remainder *= 10;
        quotientDigits.push_back(remainder / y);
        remainder %= y;
    }
    
    return {nonRecurringLength, recurringLength};
}

int main() {
    int x, y;
    while (std::cin >> x >> y) {
        if (x == 0 && y == 0) break;
        auto result = findRecurringPart(x, y);
        std::cout << result.first << " " << result.second << std::endl;
    }
    return 0;
}
