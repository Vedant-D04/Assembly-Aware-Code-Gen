#include <iostream>
#include <unordered_map>
#include <vector>

std::pair<int, int> find_recurring_part(int x, int y) {
    std::unordered_map<int, int> seen_remainders;
    std::vector<int> digits;
    int remainder = x % y;
    int non_repeating_length = 0;
    int repeating_length = 0;

    while (remainder != 0) {
        if (seen_remainders.find(remainder) != seen_remainders.end()) {
            break;
        }
        seen_remainders[remainder] = digits.size();
        remainder *= 10;
        digits.push_back(remainder / y);
        remainder %= y;
    }

    if (remainder == 0) {
        non_repeating_length = digits.size();
    } else {
        non_repeating_length = seen_remainders[remainder];
        repeating_length = digits.size() - non_repeating_length;
    }

    return {non_repeating_length, repeating_length};
}

int main() {
    int x, y;
    while (std::cin >> x >> y) {
        if (x == 0 && y == 0) {
            break;
        }
        auto [non_repeating, repeating] = find_recurring_part(x, y);
        std::cout << non_repeating << " " << repeating << std::endl;
    }
    return 0;
}
