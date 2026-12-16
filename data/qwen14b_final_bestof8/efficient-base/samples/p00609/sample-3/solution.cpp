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

        long long totalPower = 0;

        for (int i = 0; i < AN; ++i) {
            const Point &plane = planes[i];
            int left = 0, right = BN - 1;
            int minY = plane.y - 2 * R;
            int maxY = plane.y + 2 * R;

            while (left <= right) {
                int mid = left + (right - left) / 2;
                if (bullets[mid].x < plane.x - 2 * R) {
                    left = mid + 1;
                } else {
                    right = mid - 1;
                }
            }

            int start = left;
            right = BN - 1;
            while (left <= right) {
                int mid = left + (right - left) / 2;
                if (bullets[mid].x > plane.x + 2 * R) {
                    right = mid - 1;
                } else {
                    left = mid + 1;
                }
            }

            int end = right;
            for (int j = start; j <= end; ++j) {
                const Point &bullet = bullets[j];
                if (bullet.y >= minY && bullet.y <= maxY &&
                    sqrt((plane.x - bullet.x) * (plane.x - bullet.x) +
                         (plane.y - bullet.y) * (plane.y - bullet.y)) <= 2 * R) {
                    ++totalPower;
                }
            }
        }

        cout << totalPower << '\n';
    }

    return 0;
}
