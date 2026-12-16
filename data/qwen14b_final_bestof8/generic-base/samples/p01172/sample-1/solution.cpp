#include <iostream>
#include <unordered_map>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int x, y;
    while (std::cin >> x >> y && !(x == 0 && y == 0)) {
        std::unordered_map<int, int> seen;
        std::vector<int> remainder_positions;

        int non_recurring = 0;
        int recurring_start = -1;
        int recurring_length = 0;

        while (x != 0) {
            if (seen.count(x)) {
                recurring_start = seen[x];
                recurring_length = remainder_positions.size() - recurring_start;
                break;
            }
            seen[x] = remainder_positions.size();
            x *= 10;
            int digit = x / y;
            x %= y;
            if (non_recurring == 0 && digit == 0) {
                non_recurring++;
            } else {
                non_recurring = 0;
            }
            remainder_positions.push_back(digit);
        }

        if (recurring_start == -1) {
            recurring_length = 0;
        }

        std::cout << non_recurring << " " << recurring_length << "\n";
    }

    return 0;
}
