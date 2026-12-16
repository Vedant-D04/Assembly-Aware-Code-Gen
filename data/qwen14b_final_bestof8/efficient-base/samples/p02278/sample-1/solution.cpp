#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<int> w(n);
    vector<int> original_positions(n);
    vector<bool> visited(n, false);

    for (int i = 0; i < n; ++i) {
        cin >> w[i];
        original_positions[w[i]] = i;
    }

    long long total_cost = 0;

    for (int i = 0; i < n; ++i) {
        if (!visited[i]) {
            int cycle_length = 0;
            int min1 = INT_MAX, min2 = INT_MAX;
            int current = i;
            do {
                visited[current] = true;
                int original_index = original_positions[w[current]];
                if (w[current] < min1) {
                    min2 = min1;
                    min1 = w[current];
                } else if (w[current] < min2) {
                    min2 = w[current];
                }
                current = original_index;
                ++cycle_length;
            } while (current != i);

            if (cycle_length > 1) {
                total_cost += (min1 + min2);
            }
        }
    }

    cout << total_cost << '\n';
    return 0;
}
