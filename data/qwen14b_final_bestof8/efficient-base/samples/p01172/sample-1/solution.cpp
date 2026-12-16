#include <iostream>
#include <unordered_map>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long x, y;
    while (cin >> x >> y && (x != 0 || y != 0)) {
        unordered_map<long long, int> remainder_positions;
        int non_repeating = 0;
        int repeating_length = 0;

        // Simulate long division
        long long remainder = x % y;
        bool in_loop = false;
        int start_loop = -1;

        while (remainder != 0 && !in_loop) {
            if (remainder_positions.find(remainder) != remainder_positions.end()) {
                in_loop = true;
                start_loop = remainder_positions[remainder];
                break;
            }
            remainder_positions[remainder] = non_repeating + repeating_length;
            remainder *= 10;
            if (remainder >= y) {
                non_repeating++;
                remainder -= y;
            } else {
                repeating_length++;
            }
        }

        if (in_loop) {
            cout << non_repeating << " " << repeating_length - (non_repeating - start_loop) << "\n";
        } else {
            cout << non_repeating << " 0\n";
        }
    }

    return 0;
}
