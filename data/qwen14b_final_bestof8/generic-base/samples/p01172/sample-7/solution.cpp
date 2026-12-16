#include <iostream>
#include <unordered_map>

int main() {
    int x, y;
    while (std::cin >> x >> y && x != 0) {
        std::unordered_map<int, int> seen_remainders;
        int non_recurring = 0;
        int recurring_length = 0;

        // Simulate long division to find recurring part
        while (x != 0) {
            if (seen_remainders.count(x)) {
                recurring_length = seen_remainders[x];
                break;
            }
            seen_remainders[x] = non_recurring++;
            x *= 10;
            if (x < y) continue;
            x -= y;
        }

        std::cout << non_recurring - recurring_length << " " << recurring_length << "\n";
    }
}
