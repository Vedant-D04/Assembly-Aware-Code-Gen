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
        for (int i = 0; i < AN; ++i) {
            cin >> planes[i].x >> planes[i].y;
        }
        for (int i = 0; i < BN; ++i) {
            cin >> bullets[i].x >> bullets[i].y;
        }

        sort(planes.begin(), planes.end(), compareX);
        sort(bullets.begin(), bullets.end(), compareX);

        int totalPower = 0;
        for (int i = 0; i < AN; ++i) {
            int left = 0, right = BN - 1;
            while (left <= right) {
                int mid = (left + right) / 2;
                if (bullets[mid].x < planes[i].x - 2 * R) {
                    left = mid + 1;
                } else {
                    right = mid - 1;
                }
            }
            int start = left;

            right = BN - 1;
            left = 0;
            while (left <= right) {
                int mid = (left + right) / 2;
                if (bullets[mid].x > planes[i].x + 2 * R) {
                    right = mid - 1;
                } else {
                    left = mid + 1;
                }
            }
            int end = right;

            int count = 0;
            for (int j = start; j <= end; ++j) {
                if (abs(bullets[j].x - planes[i].x) <= 2 * R && abs(bullets[j].y - planes[i].y) <= 2 * R) {
                    double distSquared = (bullets[j].x - planes[i].x) * (bullets[j].x - planes[i].x) +
                                          (bullets[j].y - planes[i].y) * (bullets[j].y - planes[i].y);
                    if (distSquared <= (2 * R) * (2 * R)) {
                        ++count;
                    }
                }
            }
            totalPower += count;
        }

        cout << totalPower << "\n";
    }

    return 0;
}
