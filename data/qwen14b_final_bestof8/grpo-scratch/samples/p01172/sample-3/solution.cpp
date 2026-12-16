#include <iostream>
#include <unordered_map>
#include <vector>

std::pair<int, int> findRecurringPart(int x, int y) {
    std::unordered_map<int, int> remainderIndex;
    std::vector<int> digits;
    
    int nonRecurring = 0;
    while (x != 0) {
        if (remainderIndex.find(x) != remainderIndex.end()) {
            break;
        }
        remainderIndex[x] = nonRecurring;
        x *= 10;
        int digit = x / y;
        x %= y;
        digits.push_back(digit);
        nonRecurring++;
    }
    
    int recurringLength = 0;
    if (x != 0) {
        recurringLength = nonRecurring - remainderIndex[x];
    }
    
    return {nonRecurring - recurringLength, recurringLength};
}

int main() {
    int x, y;
    while (std::cin >> x >> y && (x != 0 || y != 0)) {
        auto result = findRecurringPart(x, y);
        std::cout << result.first << " " << result.second << std::endl;
    }
    return 0;
}
