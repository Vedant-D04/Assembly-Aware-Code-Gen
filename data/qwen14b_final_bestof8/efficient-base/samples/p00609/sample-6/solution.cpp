#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

struct Point {
    int x, y;
};

bool compareX(const Point &p1, const Point &p2) {
    return p1.x < p2.x;
}

bool compareY(const Point &p1, const Point &p2) {
    return p1.y < p2.y;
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

        long long total_power = 0;

        for (int i = 0; i < AN; ++i) {
            int x = planes[i].x - 2 * R;
            int y = planes[i].x + 2 * R;
            int left = 0, right = BN - 1;

            while (left <= right) {
                int mid = (left + right) / 2;
                if (bullets[mid].x < x) {
                    left = mid + 1;
                } else {
                    right = mid - 1;
                }
            }

            int start = left;

            left = 0;
            right = BN - 1;

            while (left <= right) {
                int mid = (left + right) / 2;
                if (bullets[mid].x > y) {
                    right = mid - 1;
                } else {
                    left = mid + 1;
                }
            }

            int end = right;

            for (int j = start; j <= end; ++j) {
                if (abs(planes[i].y - bullets[j].y) <= 2 * R) {
                    ++total_power;
                }
            }
        }

        cout << total_power << '\n';
    }

    return 0;
}
