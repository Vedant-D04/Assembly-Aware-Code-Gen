#include <iostream>
#include <unordered_map>
#include <vector>

std::pair<int, int> findRecurringCycle(int x, int y) {
    std::unordered_map<int, int> seen;
    std::vector<int> remainders;
    int nonRecurring = 0;

    while (x != 0) {
        if (seen.find(x) != seen.end()) {
            break;
        }
        seen[x] = remainders.size();
        x *= 10;
        remainders.push_back(x / y);
        x %= y;
        if (x == 0) {
            break;
        }
        if (remainders.size() == 1 && x == remainders[0]) {
            nonRecurring++;
        }
    }

    if (x == 0) {
        return {nonRecurring, 0};
    }

    int start = seen[x];
    int cycleLength = remainders.size() - start;
    return {nonRecurring, cycleLength};
}

int main() {
    int x, y;
    while (std::cin >> x >> y) {
        if (x == 0 && y == 0) {
            break;
        }
        auto result = findRecurringCycle(x, y);
        std::cout << result.first << " " << result.second << "\n";
    }
    return 0;
}
