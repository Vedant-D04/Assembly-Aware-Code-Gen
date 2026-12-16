#include <iostream>
#include <vector>
#include <unordered_map>

std::pair<int, int> findRecurringPart(int x, int y) {
    // Perform integer division to get the initial non-recurring part
    int non_recurring_length = 0;
    while (x % y != 0) {
        x *= 10;
        non_recurring_length++;
    }
    
    // If the result is an integer, there's no recurring part
    if (non_recurring_length == 0) {
        return {0, 0};
    }

    // Now, we need to find the recurring part
    std::unordered_map<int, int> seen_remainders;
    int remainder = x % y;
    int recurring_length = 0;

    // Simulate the division process to find the recurring part
    while (remainder != 0 && seen_remainders.find(remainder) == seen_remainders.end()) {
        seen_remainders[remainder] = recurring_length;
        remainder *= 10;
        recurring_length++;
    }

    // If remainder is zero, there's no recurring part
    if (remainder == 0) {
        return {non_recurring_length, 0};
    }

    // The length of the recurring part
    int start_of_recurring = seen_remainders[remainder];
    return {non_recurring_length, recurring_length - start_of_recurring};
}

int main() {
    int x, y;
    while (std::cin >> x >> y) {
        if (x == 0 && y == 0) break;
        auto [non_recurring, recurring] = findRecurringPart(x, y);
        std::cout << non_recurring << " " << recurring << std::endl;
    }
    return 0;
}
