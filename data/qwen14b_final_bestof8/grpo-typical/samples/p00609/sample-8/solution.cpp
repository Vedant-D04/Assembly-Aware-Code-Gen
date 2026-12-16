#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath>

#define EPS (1e-10)
#define EQ(a, b) (std::fabs((a) - (b)) < EPS)

using namespace std;

int main() {
    int an, bn, r;
    vector<pair<int, int>> planes;
    vector<pair<int, int>> bullets;
    while (cin >> an >> bn >> r && !(an == 0 && bn == 0 && r == 0)) {
        planes.clear();
        bullets.clear();
        planes.reserve(an);
        bullets.reserve(bn);

        for (int i = 0; i < an; ++i) {
            int x, y;
            cin >> x >> y;
            planes.emplace_back(x, y);
        }

        for (int i = 0; i < bn; ++i) {
            int x, y;
            cin >> x >> y;
            bullets.emplace_back(x, y);
        }

        sort(bullets.begin(), bullets.end());

        int sum = 0;
        for (const auto& [px, py] : planes) {
            int minX = max(0, px - 4 * r);
            int maxX = min(9999, px + 4 * r);
            double d = 4 * r * r;
            for (int x = minX; x <= maxX; ++x) {
                auto it = lower_bound(bullets.begin(), bullets.end(), make_pair(x, py - 2 * r));
                if (it != bullets.end() && it->first == x) {
                    double d1 = (it->second - py) * (it->second - py);
                    double d2 = (it->second + 2 * r - py) * (it->second + 2 * r - py);
                    if (d1 <= d || d2 <= d) {
                        sum++;
                    }
                }
            }
        }
        cout << sum << '\n';
    }
    return 0;
}
