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

int countWithinRadius(const vector<Point> &points, int x, int y, int R) {
    int count = 0;
    for (const auto &p : points) {
        if (pow(p.x - x, 2) + pow(p.y - y, 2) <= 4 * R * R) {
            count++;
        }
    }
    return count;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int AN, BN, R;
    while (cin >> AN >> BN >> R) {
        if (AN == 0 && BN == 0) break;

        vector<Point> planes(AN);
        vector<Point> bullets(BN);

        for (int i = 0; i < AN; ++i) {
            cin >> planes[i].x >> planes[i].y;
        }
        for (int i = 0; i < BN; ++i) {
            cin >> bullets[i].x >> bullets[i].y;
        }

        sort(planes.begin(), planes.end(), compareX);
        sort(bullets.begin(), bullets.end(), compareX);

        int totalPower = 0;
        for (const auto &plane : planes) {
            auto lb = lower_bound(bullets.begin(), bullets.end(), plane, [&](const Point &bullet, const Point &plane) {
                return bullet.x < plane.x - 2 * R;
            });
            auto ub = upper_bound(bullets.begin(), bullets.end(), plane, [&](const Point &plane, const Point &bullet) {
                return plane.x + 2 * R < bullet.x;
            });

            vector<Point> nearbyBullets(ub - lb);
            copy(lb, ub, nearbyBullets.begin());
            sort(nearbyBullets.begin(), nearbyBullets.end(), compareY);

            totalPower += countWithinRadius(nearbyBullets, plane.x, plane.y, R);
        }

        cout << totalPower << '\n';
    }

    return 0;
}
