#include <bits/stdc++.h>
using namespace std;

struct Point {
    int x, y;
};

inline int dist2(const Point& a, const Point& b) {
    return (a.x - b.x) * (a.x - b.x) + (a.y - b.y) * (a.y - b.y);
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

        sort(planes.begin(), planes.end(), [](const Point& a, const Point& b) {
            return a.x < b.x || (a.x == b.x && a.y < b.y);
        });

        sort(bullets.begin(), bullets.end(), [](const Point& a, const Point& b) {
            return a.x < b.x || (a.x == b.x && a.y < b.y);
        });

        int total_power = 0;
        int bj = 0;
        int br = 0;

        for (int bi = 0; bi < BN; ++bi) {
            while (bj < AN && planes[bj].x < bullets[bi].x - 2 * R) ++bj;
            while (br < AN && planes[br].x <= bullets[bi].x + 2 * R) ++br;

            for (int j = bj; j < br; ++j) {
                if (dist2(planes[j], bullets[bi]) <= 4 * R * R) {
                    ++total_power;
                }
            }
        }

        cout << total_power << '\n';
    }

    return 0;
}
