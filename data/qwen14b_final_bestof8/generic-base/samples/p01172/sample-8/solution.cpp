#include <iostream>
#include <unordered_map>

std::pair<int, int> findRecurringCycle(int x, int y) {
    std::unordered_map<int, int> seen;
    int remainder = x % y;
    int nonRepeatingCount = 0;
    int repeatingLength = 0;

    while (remainder != 0 && seen.find(remainder) == seen.end()) {
        seen[remainder] = nonRepeatingCount;
        remainder *= 10;
        nonRepeatingCount++;
        if (remainder >= y) {
            remainder %= y;
        }
    }

    if (remainder == 0) {
        return {nonRepeatingCount, 0};
    } else {
        int start = seen[remainder];
        repeatingLength = nonRepeatingCount - start;
        return {start, repeatingLength};
    }
}

int main() {
    int x, y;
    while (std::cin >> x >> y) {
        if (x == 0 && y == 0) break;
        auto [nonRepeating, repeating] = findRecurringCycle(x, y);
        std::cout << nonRepeating << " " << repeating << std::endl;
    }
    return 0;
}
