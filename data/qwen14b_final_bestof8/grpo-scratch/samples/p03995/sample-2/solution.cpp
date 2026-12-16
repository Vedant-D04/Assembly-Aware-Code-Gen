#include <iostream>
#include <vector>
#include <unordered_map>
#include <algorithm>

using namespace std;

int main() {
    int R, C, N;
    cin >> R >> C >> N;

    vector<pair<int, int>> values;
    vector<bool> filled(R * C, false);

    for (int i = 0; i < N; ++i) {
        int r, c, a;
        cin >> r >> c >> a;
        --r; --c;
        values.emplace_back(a, r * C + c);
        filled[r * C + c] = true;
    }

    // Sort values by position to process them in order
    sort(values.begin(), values.end(), [](const pair<int, int>& a, const pair<int, int>& b) {
        return a.second < b.second;
    });

    unordered_map<int, int> parity_map;

    for (const auto& [value, pos] : values) {
        int row = pos / C;
        int col = pos % C;

        // Check top-left and bottom-right
        if (row > 0 && col > 0) {
            int key = (row - 1) * C + col - 1;
            if (parity_map.count(key)) {
                if (parity_map[key] != value) {
                    cout << "No\n";
                    return 0;
                }
            } else {
                parity_map[key] = value;
            }
        }

        // Check top-right and bottom-left
        if (row > 0 && col < C - 1) {
            int key = (row - 1) * C + col + 1;
            if (parity_map.count(key)) {
                if (parity_map[key] != value) {
                    cout << "No\n";
                    return 0;
                }
            } else {
                parity_map[key] = value;
            }
        }
    }

    cout << "Yes\n";
    return 0;
}
