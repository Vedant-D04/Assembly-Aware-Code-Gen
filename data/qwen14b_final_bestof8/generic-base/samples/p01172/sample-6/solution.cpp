#include <iostream>
#include <unordered_map>
#include <vector>

std::pair<int, int> findRecurringCycle(int x, int y) {
    std::unordered_map<int, int> seen;
    int remainder = x % y;
    int non_repeating = 0;

    while (remainder != 0 && seen.find(remainder) == seen.end()) {
        seen[remainder] = non_repeating;
        remainder *= 10;
        non_repeating++;
        remainder %= y;
    }

    if (remainder == 0) {
        return {non_repeating, 0};
    } else {
        int cycle_start = seen[remainder];
        return {cycle_start, non_repeating - cycle_start};
    }
}

int main() {
    int x, y;
    while (std::cin >> x >> y && (x != 0 || y != 0)) {
        auto result = findRecurringCycle(x, y);
        std::cout << result.first << " " << result.second << std::endl;
    }
    return 0;
}
