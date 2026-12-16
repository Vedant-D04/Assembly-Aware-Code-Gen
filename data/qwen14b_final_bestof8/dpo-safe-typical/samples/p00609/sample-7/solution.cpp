#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath>

#define EPS (1e-10)
#define EQ(a,b) (abs((a)-(b))<EPS)

using namespace std;

int main() {
    int an, bn, r;
    vector<pair<int, int>> planes;
    vector<pair<int, int>> bullets;
    int sum;

    while (cin >> an >> bn >> r && !(an == 0 && bn == 0 && r == 0)) {
        planes.clear();
        bullets.clear();
        planes.reserve(an);
        bullets.reserve(bn);

        for (int i = 0; i < an; ++i) {
            int px, py;
            cin >> px >> py;
            planes.emplace_back(px, py);
        }

        for (int i = 0; i < bn; ++i) {
            int px, py;
            cin >> px >> py;
            bullets.emplace_back(px, py);
        }

        sort(bullets.begin(), bullets.end());

        sum = 0;
        for (const auto& plane : planes) {
            int px = plane.first;
            int py = plane.second;
            int minx = max(0, px - 4 * r);
            int maxx = min(9999, px + 4 * r);

            int lolimit = py - (int)(sqrt(16 * r * r - (px - minx) * (px - minx)) + EPS);
            int ovlimit = py + (int)(sqrt(16 * r * r - (px - minx) * (px - minx)) + EPS);

            auto it1 = lower_bound(bullets.begin(), bullets.end(), make_pair(minx, lolimit));
            auto it2 = upper_bound(bullets.begin(), bullets.end(), make_pair(maxx, ovlimit));

            sum += it2 - it1;
        }

        cout << sum << '\n';
    }

    return 0;
}
