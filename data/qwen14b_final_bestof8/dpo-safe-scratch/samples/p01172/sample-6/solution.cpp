#include <iostream>
#include <unordered_map>
#include <vector>

std::pair<int, int> findRecurringCycle(int x, int y) {
    std::unordered_map<int, int> remainderPositions;
    std::vector<int> digits;
    int position = 0;

    // Handle non-repeating part
    while (x != 0) {
        if (remainderPositions.find(x) != remainderPositions.end()) {
            break;
        }
        remainderPositions[x] = position;
        x *= 10;
        digits.push_back(x / y);
        x %= y;
        position++;
    }

    int nonRepeatingLength = remainderPositions.size();
    int cycleLength = 0;

    if (x != 0) {
        cycleLength = position - remainderPositions[x];
    }

    return {nonRepeatingLength, cycleLength};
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
