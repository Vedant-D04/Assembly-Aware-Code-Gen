#include <iostream>
#include <unordered_map>
#include <vector>

std::pair<int, int> findRecurringCycle(int x, int y) {
    std::unordered_map<int, int> seen;
    std::vector<int> remainders;
    int nonRecurring = 0;

    // Calculate the integer part
    while (x < y) {
        x *= 10;
        ++nonRecurring;
    }

    // Calculate the fractional part
    while (x != 0) {
        if (seen.count(x)) {
            int start = seen[x];
            return {nonRecurring, static_cast<int>(remainders.size()) - start};
        }
        seen[x] = static_cast<int>(remainders.size());
        remainders.push_back(x);
        x = x % y * 10;
    }

    return {nonRecurring, 0};
}

int main() {
    int x, y;
    while (std::cin >> x >> y && (x || y)) {
        auto result = findRecurringCycle(x, y);
        std::cout << result.first << " " << result.second << "\n";
    }
    return 0;
}
