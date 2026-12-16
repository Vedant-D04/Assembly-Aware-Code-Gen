#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath>

#define EPS (1e-10)
#define EQ(a, b) (abs((a) - (b)) < EPS)

using namespace std;

int main() {
    int an, bn, r;
    int flyX[100001];
    int flyY[100001];
    int px, py;
    vector<pair<int, int>> energy[10001];
    int sum;

    while (cin >> an >> bn >> r && !(an == 0 && bn == 0 && r == 0)) {
        for (int i = 0; i < 10001; ++i) {
            energy[i].clear();
        }
        for (int i = 0; i < an; ++i) {
            cin >> flyX[i] >> flyY[i];
        }
        for (int i = 0; i < bn; ++i) {
            cin >> px >> py;
            energy[px].emplace_back(py, py + 4 * r);
        }
        for (int i = 0; i < 10001; ++i) {
            sort(energy[i].begin(), energy[i].end());
        }
        sum = 0;
        for (int i = 0; i < an; ++i) {
            int minX = max(0, flyX[i] - 4 * r);
            int maxX = min(9999, flyX[i] + 4 * r);
            for (int j = minX; j <= maxX; ++j) {
                if (energy[j].empty()) continue;
                auto lower = lower_bound(energy[j].begin(), energy[j].end(), make_pair(flyY[i] - 4 * r, 0));
                auto upper = upper_bound(lower, energy[j].end(), make_pair(flyY[i] + 4 * r, 100000));
                sum += (upper - lower);
            }
        }
        cout << sum << '\n';
    }

    return 0;
}
