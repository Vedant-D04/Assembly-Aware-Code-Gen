#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

struct Point {
    int x, y;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    while (true) {
        int n, m, t, p;
        cin >> n >> m >> t >> p;
        if (n == 0 && m == 0 && t == 0 && p == 0) break;

        vector<pair<int, int>> folds(t);
        for (int i = 0; i < t; ++i) {
            cin >> folds[i].first >> folds[i].second;
        }

        vector<Point> punches(p);
        for (int i = 0; i < p; ++i) {
            cin >> punches[i].x >> punches[i].y;
        }

        // Apply folds
        for (const auto& fold : folds) {
            if (fold.first == 1) { // Vertical fold
                for (auto& punch : punches) {
                    if (punch.x > fold.second) {
                        punch.x = n - 1 - (punch.x - fold.second);
                    }
                }
                n = fold.second;
            } else { // Horizontal fold
                for (auto& punch : punches) {
                    if (punch.y > fold.second) {
                        punch.y = m - 1 - (punch.y - fold.second);
                    }
                }
                m = fold.second;
            }
        }

        // Count unique punches
        vector<vector<bool>> grid(n, vector<bool>(m, false));
        for (const auto& punch : punches) {
            grid[punch.x][punch.y] = true;
        }

        // Output the number of holes for each punch
        for (const auto& punch : punches) {
            cout << (grid[punch.x][punch.y] ? 1 : 0) << '\n';
        }
    }

    return 0;
}
