#include <iostream>
#include <unordered_map>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int x, y;
    while (cin >> x >> y && (x != 0 || y != 0)) {
        unordered_map<int, int> seen_remainders;
        int non_repeating = 0;
        int repeating_length = 0;

        // Handle the integer part
        if (x >= y) {
            non_repeating = x / y;
            x %= y;
        }

        // Simulate the division process
        while (x != 0) {
            if (seen_remainders.find(x) != seen_remainders.end()) {
                repeating_length = seen_remainders.size() - seen_remainders[x];
                break;
            }
            seen_remainders[x] = seen_remainders.size();
            x *= 10;
            if (x >= y) {
                x -= y;
            }
        }

        cout << non_repeating << " " << repeating_length << "\n";
    }

    return 0;
}
