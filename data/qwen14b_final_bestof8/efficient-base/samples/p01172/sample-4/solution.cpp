#include <iostream>
#include <vector>
#include <unordered_map>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int x, y;
    while (cin >> x >> y && x != 0 && y != 0) {
        vector<int> remainder_positions;
        unordered_map<int, int> seen_remainders;
        int non_repeating_count = 0;
        int repeating_length = 0;

        while (x != 0) {
            if (seen_remainders.find(x) != seen_remainders.end()) {
                repeating_length = remainder_positions.size() - seen_remainders[x];
                break;
            }
            seen_remainders[x] = remainder_positions.size();
            remainder_positions.push_back(x);
            x *= 10;
            if (x < y) {
                if (non_repeating_count == 0) {
                    non_repeating_count++;
                }
                x *= 10;
            }
            int quotient = x / y;
            x %= y;
        }

        cout << non_repeating_count - 1 << " " << repeating_length << "\n";
    }

    return 0;
}
