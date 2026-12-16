#include <iostream>
#include <unordered_map>
#include <vector>

std::pair<int, int> findRecurringPart(int x, int y) {
    std::unordered_map<int, int> remainderPositions;
    std::vector<int> digits;
    int position = 0;

    // Handle the non-recurring part
    while (x != 0) {
        if (remainderPositions.find(x) != remainderPositions.end()) {
            break;
        }
        remainderPositions[x] = position;
        x *= 10;
        int digit = x / y;
        x %= y;
        digits.push_back(digit);
        position++;
    }

    if (x == 0) {
        return {position, 0}; // Finite decimal
    }

    // Find the start of the recurring part
    int start = remainderPositions[x];
    int length = position - start;

    return {start, length};
}

int main() {
    int x, y;
    while (std::cin >> x >> y && (x != 0 || y != 0)) {
        auto result = findRecurringPart(x, y);
        std::cout << result.first << " " << result.second << std::endl;
    }
    return 0;
}
