#include <iostream>
#include <unordered_map>
#include <vector>

std::pair<int, int> findRecurringPart(int x, int y) {
    std::unordered_map<int, int> remainderIndex;
    std::vector<int> digits;
    int nonRecurringCount = 0;
    int recurringLength = 0;

    // Handle the integer part
    if (x >= y) {
        nonRecurringCount = x / y;
        x %= y;
    }

    // Process the fractional part
    while (x != 0) {
        if (remainderIndex.find(x) != remainderIndex.end()) {
            recurringLength = digits.size() - remainderIndex[x];
            break;
        }
        remainderIndex[x] = digits.size();
        x *= 10;
        digits.push_back(x / y);
        x %= y;
    }

    return {nonRecurringCount, recurringLength};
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
