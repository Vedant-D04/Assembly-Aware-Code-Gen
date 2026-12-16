#include <bits/stdc++.h>
using namespace std;

struct Point {
    int x, y;
};

double dist(Point p1, Point p2) {
    return sqrt((p1.x - p2.x) * (p1.x - p2.x) + (p1.y - p2.y) * (p1.y - p2.y));
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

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

        long long total_power = 0;

        for (int i = 0; i < AN; ++i) {
            int power = 0;
            for (int j = 0; j < BN; ++j) {
                if (dist(planes[i], bullets[j]) <= 2 * R) {
                    ++power;
                }
            }
            total_power += power;
        }

        cout << total_power << "\n";
    }

    return 0;
}
