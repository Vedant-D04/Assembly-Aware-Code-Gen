#include <iostream>
#include <vector>
#include <cmath>
#include <algorithm>

using namespace std;

struct Point {
    int x, y;
};

bool compareX(const Point &a, const Point &b) {
    return a.x < b.x;
}

bool compareY(const Point &a, const Point &b) {
    return a.y < b.y;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int AN, BN, R;
    while (cin >> AN >> BN >> R) {
        if (AN == 0 && BN == 0) break;

        vector<Point> planes(AN), bullets(BN);
        for (auto &p : planes) cin >> p.x >> p.y;
        for (auto &b : bullets) cin >> b.x >> b.y;

        sort(planes.begin(), planes.end(), compareX);
        sort(bullets.begin(), bullets.end(), compareX);

        int totalPower = 0;
        for (const auto &plane : planes) {
            int minDist = max(0, plane.x - R);
            int maxDist = plane.x + R;
            auto lb = lower_bound(bullets.begin(), bullets.end(), Point{minDist, 0}, compareX);
            auto ub = upper_bound(bullets.begin(), bullets.end(), Point{maxDist, 0}, compareX);

            for (auto it = lb; it != ub; ++it) {
                if (abs(plane.y - it->y) <= 2 * R) {
                    totalPower++;
                }
            }
        }

        cout << totalPower << '\n';
    }

    return 0;
}
