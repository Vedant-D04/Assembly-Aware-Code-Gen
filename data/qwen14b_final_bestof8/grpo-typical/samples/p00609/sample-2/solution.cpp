#include <iostream>
#include <vector>
#include <cmath>
#include <algorithm>

#define EPS (1e-10)
#define EQ(a,b) (abs((a)-(b))<EPS)

using namespace std;

int main() {
    int an, bn, r;
    int flyX[100001];
    int flyY[100001];
    int px, py;
    vector<pair<int, int>> energy;
    int sum;

    while (cin >> an >> bn >> r && !(an == 0 && bn == 0 && r == 0)) {
        for (int i = 0; i < an; ++i) {
            cin >> flyX[i] >> flyY[i];
        }
        energy.clear();
        energy.reserve(bn);
        for (int i = 0; i < bn; ++i) {
            cin >> px >> py;
            energy.emplace_back(px, py);
        }

        sum = 0;
        for (int i = 0; i < an; ++i) {
            int minx = max(0, flyX[i] - 4 * r);
            int maxx = min(9999, flyX[i] + 4 * r);
            for (int j = minx; j <= maxx; ++j) {
                int dx = flyX[i] - j;
                int dy_min = -int(sqrt(16 * r * r - dx * dx) + flyY[i] + EPS);
                int dy_max = int(sqrt(16 * r * r - dx * dx) + flyY[i] + EPS);
                for (const auto& p : energy) {
                    if (p.first == j && p.second >= dy_min && p.second <= dy_max) {
                        ++sum;
                    }
                }
            }
        }
        cout << sum << '\n';
    }

    return 0;
}
