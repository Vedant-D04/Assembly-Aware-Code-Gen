#include <iostream>
#include <unordered_map>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int x, y;
    while (std::cin >> x >> y && (x || y)) {
        std::unordered_map<int, int> seen;
        std::vector<int> remainder_positions;
        int remainder = x % y;
        int non_recurring = 0;

        while (remainder && seen.find(remainder) == seen.end()) {
            seen[remainder] = remainder_positions.size();
            remainder *= 10;
            remainder_positions.push_back(remainder / y);
            remainder %= y;
        }

        if (remainder == 0) {
            std::cout << non_recurring << " 0\n";
        } else {
            int start = seen[remainder];
            int length = remainder_positions.size() - start;
            std::cout << start << " " << length << "\n";
        }
    }

    return 0;
}
