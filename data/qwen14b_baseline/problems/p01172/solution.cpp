#include <iostream>
#include <unordered_map>
#include <vector>

std::pair<int, int> findRecurringPart(int x, int y) {
    std::unordered_map<int, int> seenRemainders;
    std::vector<int> digits;
    int remainder = x % y;
    int nonRecurringLength = 0;
    int recurringLength = 0;

    // Find non-recurring part
    while (remainder != 0 && seenRemainders.find(remainder) == seenRemainders.end()) {
        seenRemainders[remainder] = digits.size();
        remainder *= 10;
        int digit = remainder / y;
        digits.push_back(digit);
        remainder %= y;
        if (remainder == 0) {
            break;
        }
    }

    // If remainder is zero, there's no recurring part
    if (remainder == 0) {
        return {digits.size(), 0};
    }

    // Find the start of the recurring part
    nonRecurringLength = seenRemainders[remainder];
    recurringLength = digits.size() - nonRecurringLength;

    return {nonRecurringLength, recurringLength};
}

int main() {
    int x, y;
    while (std::cin >> x >> y) {
        if (x == 0 && y == 0) {
            break;
        }
        auto result = findRecurringPart(x, y);
        std::cout << result.first << " " << result.second << std::endl;
    }
    return 0;
}
