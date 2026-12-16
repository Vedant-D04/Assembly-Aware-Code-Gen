#include <iostream>
#include <unordered_map>
#include <vector>
#include <cmath>

using namespace std;

int main() {
    int an, bn, r;
    while (cin >> an >> bn >> r && !(an == 0 && bn == 0 && r == 0)) {
        unordered_map<int, vector<int>> energy;
        vector<pair<int, int>> planes(an);

        for (int i = 0; i < an; ++i) {
            cin >> planes[i].first >> planes[i].second;
        }

        for (int i = 0; i < bn; ++i) {
            int px, py;
            cin >> px >> py;
            energy[px].push_back(py);
        }

        for (auto& [key, value] : energy) {
            sort(value.begin(), value.end());
        }

        int sum = 0;
        for (const auto& plane : planes) {
            int minX = max(0, plane.first - 4 * r);
            int maxX = min(9999, plane.first + 4 * r);
            for (int j = minX; j <= maxX; ++j) {
                if (!energy.count(j)) continue;
                int ovlimit = (int)(sqrt((double)(16 * r * r - (plane.first - j) * (plane.first - j))) + plane.second) + 1;
                int lolimit = (int)(-sqrt((double)(16 * r * r - (plane.first - j) * (plane.first - j))) + plane.second);
                auto it1 = lower_bound(energy[j].begin(), energy[j].end(), lolimit);
                auto it2 = upper_bound(energy[j].begin(), energy[j].end(), ovlimit);
                sum += it2 - it1;
            }
        }
        cout << sum << '\n';
    }
    return 0;
}
