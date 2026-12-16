#include <iostream>
#include <unordered_map>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int x, y;
    while (cin >> x >> y) {
        if (x == 0 && y == 0) break;

        unordered_map<int, int> seen_remainders;
        int non_repeating = 0;
        int repeating_length = 0;

        // Calculate the integer part
        int integer_part = x / y;
        x %= y;

        // Process the fractional part
        while (x != 0) {
            if (seen_remainders.find(x) != seen_remainders.end()) {
                repeating_length = seen_remainders.size() - seen_remainders[x];
                break;
            }
            seen_remainders[x] = seen_remainders.size();
            x *= 10;
            int digit = x / y;
            x %= y;
            non_repeating++;
        }

        cout << non_repeating - repeating_length << " " << repeating_length << "\n";
    }

    return 0;
}
