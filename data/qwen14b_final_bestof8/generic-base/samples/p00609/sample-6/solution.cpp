#include <iostream>
#include <vector>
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
    cin.tie(0);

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
        for (int i = 0; i < AN; ++i) {
            int px = planes[i].x;
            int py = planes[i].y;
            int start = lower_bound(bullets.begin(), bullets.end(), Point{px - 2 * R, 0}, compareX) - bullets.begin();
            int end = upper_bound(bullets.begin(), bullets.end(), Point{px + 2 * R, 0}, compareX) - bullets.begin();

            vector<Point> filteredBullets(bullets.begin() + start, bullets.begin() + end);
            sort(filteredBullets.begin(), filteredBullets.end(), compareY);

            int count = 0;
            for (int j = 0; j < filteredBullets.size(); ++j) {
                int bx = filteredBullets[j].x;
                int by = filteredBullets[j].y;
                if (abs(px - bx) <= 2 * R && abs(py - by) <= 2 * R) {
                    ++count;
                }
            }

            totalPower += count;
        }

        cout << totalPower << "\n";
    }

    return 0;
}
