#include <iostream>
#include <unordered_map>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int x, y;
    while (cin >> x >> y && (x || y)) {
        unordered_map<int, int> seen;
        int non_recurring = 0;
        int recurring_length = 0;
        
        // Normalize x to be less than y
        if (x >= y) {
            non_recurring = x / y;
            x %= y;
        }

        // Process the decimal part
        while (x != 0) {
            x *= 10;
            if (seen.count(x)) {
                recurring_length = seen[x];
                break;
            }
            seen[x] = recurring_length;
            x %= y;
            ++recurring_length;
        }

        cout << non_recurring << ' ' << recurring_length << '\n';
    }

    return 0;
}
