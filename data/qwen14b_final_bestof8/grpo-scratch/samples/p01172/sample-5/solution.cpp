#include <iostream>
#include <unordered_map>
#include <vector>

std::pair<int, int> findRecurringCycle(int x, int y) {
    std::unordered_map<int, int> seenRemainders;
    std::vector<int> digits;
    int remainder = x % y;
    
    int nonRecurringLength = 0;
    while (remainder != 0 && seenRemainders.find(remainder) == seenRemainders.end()) {
        seenRemainders[remainder] = digits.size();
        remainder *= 10;
        digits.push_back(remainder / y);
        remainder %= y;
        if (digits.size() == seenRemainders[remainder]) {
            nonRecurringLength = digits.size();
        }
    }
    
    int recurringLength = 0;
    if (remainder != 0) {
        recurringLength = digits.size() - seenRemainders[remainder];
    }
    
    return {nonRecurringLength, recurringLength};
}

int main() {
    int x, y;
    while (std::cin >> x >> y) {
        if (x == 0 && y == 0) break;
        auto result = findRecurringCycle(x, y);
        std::cout << result.first << " " << result.second << std::endl;
    }
    return 0;
}
