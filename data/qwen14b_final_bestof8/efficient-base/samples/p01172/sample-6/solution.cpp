#include <iostream>
#include <unordered_map>
#include <vector>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int x, y;
    while (cin >> x >> y && (x != 0 || y != 0)) {
        vector<int> remainder_positions(y + 1, -1);
        unordered_map<int, int> seen_remainders;
        int quotient = x / y;
        int remainder = x % y;
        int non_repeating_length = 0;
        int repeating_length = 0;

        while (remainder != 0 && seen_remainders.find(remainder) == seen_remainders.end()) {
            seen_remainders[remainder] = non_repeating_length;
            remainder *= 10;
            quotient = remainder / y;
            remainder = remainder % y;
            non_repeating_length++;
        }

        if (remainder != 0) {
            repeating_length = non_repeating_length - seen_remainders[remainder];
        }

        cout << non_repeating_length - repeating_length << ' ' << repeating_length << '\n';
    }

    return 0;
}
