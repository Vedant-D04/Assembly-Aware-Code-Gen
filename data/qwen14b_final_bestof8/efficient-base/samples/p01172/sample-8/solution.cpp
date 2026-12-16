#include <iostream>
#include <unordered_map>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int x, y;
    while (cin >> x >> y && (x != 0 || y != 0)) {
        unordered_map<int, int> remainder_positions;
        int non_repeating = 0;
        int repeating_length = 0;

        // Simulate long division
        x *= 10;
        bool first = true;
        while (x > 0) {
            if (remainder_positions.count(x)) {
                repeating_length = remainder_positions[x] - non_repeating;
                break;
            }
            if (first) {
                first = false;
            } else {
                non_repeating++;
            }
            remainder_positions[x] = non_repeating;
            int digit = x / y;
            x = x % y * 10;
        }

        cout << non_repeating << ' ' << repeating_length << '\n';
    }

    return 0;
}
