#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int n, m;
    while (cin >> n >> m && n != 0 && m != 0) {
        vector<pair<int, int>> files(n);
        for (int i = 0; i < n; ++i) {
            cin >> files[i].first >> files[i].second;
        }

        // Sort files by the difference between original and compressed size
        sort(files.begin(), files.end(), [](const pair<int, int>& a, const pair<int, int>& b) {
            return a.first - a.second > b.first - b.second;
        });

        // Try to compress files
        bool possible = false;
        for (int i = 1; i <= n; ++i) {
            int total_size = 0;
            vector<bool> used(n, false);
            for (int j = 0; j < i; ++j) {
                total_size += files[j].second;
            }
            if (total_size <= m) {
                possible = true;
                break;
            }
        }

        if (possible) {
            cout << n << endl;
        } else {
            cout << "Impossible" << endl;
        }
    }
    return 0;
}
