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

    while (true) {
        int AN, BN, R;
        cin >> AN >> BN >> R;
        if (AN == 0 && BN == 0) break;

        vector<Point> planes(AN), bullets(BN);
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
            int left = 0, right = BN - 1;
            int count = 0;

            while (left <= right) {
                int mid = left + (right - left) / 2;
                int distX = abs(plane.x - bullets[mid].x);
                if (distX <= 2 * R) {
                    int minY = plane.y - 2 * R;
                    int maxY = plane.y + 2 * R;
                    int start = lower_bound(bullets.begin() + left, bullets.begin() + mid + 1, minY, [&](const Point &p, int val) { return p.y < val; }) - bullets.begin();
                    int end = upper_bound(bullets.begin() + mid, bullets.begin() + right + 1, maxY, [&](int val, const Point &p) { return val < p.y; }) - bullets.begin();
                    count += end - start;
                    break;
                } else if (bullets[mid].x < plane.x) {
                    left = mid + 1;
                } else {
                    right = mid - 1;
                }
            }

            totalPower += count;
        }

        cout << totalPower << "\n";
    }

    return 0;
}
