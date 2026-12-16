#include <iostream>
#include <vector>
#include <cmath>

using namespace std;

#define EPS (1e-10)

int main() {
    int an, bn, r;
    int flyX[100001];
    int flyY[100001];
    vector<pair<int, int>> energy;
    int sum;
    while (cin >> an >> bn >> r && !(an == 0 && bn == 0 && r == 0)) {
        energy.clear();
        for (int i = 0; i < an; ++i) {
            cin >> flyX[i] >> flyY[i];
        }
        for (int i = 0; i < bn; ++i) {
            int px, py;
            cin >> px >> py;
            energy.emplace_back(px, py);
        }
        sort(energy.begin(), energy.end());

        sum = 0;
        for (int i = 0; i < an; ++i) {
            int minX = max(0, flyX[i] - 4 * r);
            int maxX = min(9999, flyX[i] + 4 * r);
            int minY = flyY[i] - 4 * r;
            int maxY = flyY[i] + 4 * r;

            auto it1 = lower_bound(energy.begin(), energy.end(), make_pair(minX, minY));
            auto it2 = upper_bound(energy.begin(), energy.end(), make_pair(maxX, maxY));

            for (auto it = it1; it != it2; ++it) {
                int dx = flyX[i] - it->first;
                int dy = flyY[i] - it->second;
                if (dx * dx + dy * dy <= 16 * r * r) {
                    ++sum;
                }
            }
        }
        cout << sum << '\n';
    }
    return 0;
}
