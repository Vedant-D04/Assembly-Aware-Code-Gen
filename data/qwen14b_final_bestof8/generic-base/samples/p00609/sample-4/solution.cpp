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
        if (abs(p.x - x) <= 2 * R && abs(p.y - y) <= 2 * R) {
            long long dx = p.x - x;
            long long dy = p.y - y;
            if (dx * dx + dy * dy <= 4LL * R * R) {
                ++count;
            }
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

        vector<Point> planes(AN), bullets(BN);
        for (auto &plane : planes) cin >> plane.x >> plane.y;
        for (auto &bullet : bullets) cin >> bullet.x >> bullet.y;

        sort(begin(bullets), end(bullets), compareX);

        int totalFightingPower = 0;
        for (const auto &plane : planes) {
            vector<Point> relevantBullets;
            for (const auto &bullet : bullets) {
                if (bullet.x > plane.x + 2 * R) break;
                if (bullet.x >= plane.x - 2 * R) relevantBullets.push_back(bullet);
            }

            sort(begin(relevantBullets), end(relevantBullets), compareY);

            for (const auto &bullet : relevantBullets) {
                if (bullet.y > plane.y + 2 * R) break;
                if (bullet.y >= plane.y - 2 * R) {
                    totalFightingPower += countWithinRadius({bullet}, plane.x, plane.y, R);
                }
            }
        }

        cout << totalFightingPower << '\n';
    }

    return 0;
}
