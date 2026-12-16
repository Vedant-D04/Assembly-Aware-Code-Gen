#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

struct Point {
    int x, y;
};

bool compare(const Point &a, const Point &b) {
    return a.x < b.x;
}

int countInRange(vector<Point> &bullets, int x, int y, int r) {
    int cnt = 0;
    for (auto &bullet : bullets) {
        if ((x - bullet.x) * (x - bullet.x) + (y - bullet.y) * (y - bullet.y) <= (2 * r) * (2 * r)) {
            cnt++;
        }
    }
    return cnt;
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
        sort(bullets.begin(), bullets.end(), compare);
        ll totalPower = 0;
        for (auto &plane : planes) {
            auto it = lower_bound(bullets.begin(), bullets.end(), Point{plane.x - 2 * R, 0}, compare);
            int idx = it - bullets.begin();
            int cnt = 0;
            while (idx < BN && abs(plane.y - bullets[idx].y) <= 2 * R) {
                if ((plane.x - bullets[idx].x) * (plane.x - bullets[idx].x) + (plane.y - bullets[idx].y) * (plane.y - bullets[idx].y) <= (2 * R) * (2 * R)) {
                    cnt++;
                }
                idx++;
            }
            totalPower += cnt;
        }
        cout << totalPower << "\n";
    }
    return 0;
}
