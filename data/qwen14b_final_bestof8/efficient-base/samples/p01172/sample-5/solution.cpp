#include <iostream>
#include <unordered_map>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int x, y;
    while (cin >> x >> y && !(x == 0 && y == 0)) {
        unordered_map<int, int> seen_remainders;
        int non_recurring_length = 0;
        int recurring_length = 0;

        // Normalize the numbers
        int remainder = x % y;
        int index = 0;

        // Find non-recurring part
        while (remainder != 0 && seen_remainders.find(remainder) == seen_remainders.end()) {
            seen_remainders[remainder] = index++;
            remainder *= 10;
            remainder %= y;
        }

        if (remainder == 0) {
            // Finite decimal
            recurring_length = 0;
        } else {
            // Recurring decimal
            non_recurring_length = seen_remainders[remainder];
            recurring_length = index - non_recurring_length;
        }

        cout << non_recurring_length << " " << recurring_length << "\n";
    }

    return 0;
}
