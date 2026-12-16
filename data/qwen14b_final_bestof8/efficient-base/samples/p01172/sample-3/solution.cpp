#include <iostream>
#include <unordered_map>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int x, y;
    while (cin >> x >> y && (x || y)) {
        unordered_map<int, int> remainder_positions;
        int quotient = 0;
        int non_repeating_length = 0;
        int repeating_length = 0;

        // Handle the non-repeating part
        while (x > 0 && remainder_positions.find(x) == remainder_positions.end()) {
            remainder_positions[x] = non_repeating_length++;
            x *= 10;
            quotient = x / y;
            x %= y;
        }

        // If there's a repeating part, find its length
        if (x > 0) {
            repeating_length = non_repeating_length - remainder_positions[x];
        }

        cout << non_repeating_length - repeating_length << " " << repeating_length << "\n";
    }

    return 0;
}
