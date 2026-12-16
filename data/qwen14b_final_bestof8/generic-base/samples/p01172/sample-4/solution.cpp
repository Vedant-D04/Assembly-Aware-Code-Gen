#include <iostream>
#include <vector>
#include <unordered_map>

std::pair<int, int> findRecurringPart(int x, int y) {
    std::unordered_map<int, int> seen;
    int nonRecurring = 0;
    int recurringLength = 0;

    while (x != 0) {
        if (seen.count(x)) {
            recurringLength = seen[x] - nonRecurring;
            break;
        }
        seen[x] = nonRecurring++;
        x *= 10;
        if (x >= y) {
            x -= y;
        }
    }

    return {nonRecurring, recurringLength};
}

int main() {
    int x, y;
    while (std::cin >> x >> y && (x != 0 || y != 0)) {
        auto [nonRecurring, recurring] = findRecurringPart(x, y);
        std::cout << nonRecurring << " " << recurring << "\n";
    }
    return 0;
}
