#include <iostream>
#include <unordered_map>
#include <vector>

std::pair<int, int> findRecurringPart(int x, int y) {
    // To store the remainder and its corresponding position in the result
    std::unordered_map<int, int> remainderPositions;
    std::vector<int> digits;
    int remainder = x % y;

    // Position of the first digit after the decimal point
    int nonRecurringLength = 0;

    // Process the non-recurring part
    while (remainder != 0 && remainderPositions.find(remainder) == remainderPositions.end()) {
        remainderPositions[remainder] = digits.size();
        remainder *= 10;
        digits.push_back(remainder / y);
        remainder %= y;
        nonRecurringLength++;
    }

    // If remainder is zero, there is no recurring part
    if (remainder == 0) {
        return {nonRecurringLength, 0};
    }

    // Find the start of the recurring part
    int recurringStart = remainderPositions[remainder];
    int recurringLength = digits.size() - recurringStart;

    return {recurringStart, recurringLength};
}

int main() {
    int x, y;
    while (std::cin >> x >> y) {
        if (x == 0 && y == 0) {
            break;
        }
        auto [nonRecurring, recurring] = findRecurringPart(x, y);
        std::cout << nonRecurring << " " << recurring << std::endl;
    }
    return 0;
}
