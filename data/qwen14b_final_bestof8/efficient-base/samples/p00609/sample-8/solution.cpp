#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

struct Point {
    ll x, y;
};

inline bool operator<(const Point &a, const Point &b) {
    return a.x < b.x || (a.x == b.x && a.y < b.y);
}

inline ll dist2(const Point &a, const Point &b) {
    return (a.x - b.x) * (a.x - b.x) + (a.y - b.y) * (a.y - b.y);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    int AN, BN, R;
    while (cin >> AN >> BN >> R) {
        if (AN == 0 && BN == 0) break;

        vector<Point> planes(AN), bullets(BN);
        for (auto &p : planes) cin >> p.x >> p.y;
        for (auto &b : bullets) cin >> b.x >> b.y;

        sort(begin(planes), end(planes));
        sort(begin(bullets), end(bullets));

        ll total_power = 0;
        int j = 0;
        for (int i = 0; i < AN; ++i) {
            ll max_dist = (2LL * R) * (2LL * R);
            while (j < BN && bullets[j].x < planes[i].x - 2LL * R) ++j;
            while (j < BN && dist2(planes[i], bullets[j]) <= max_dist) ++j;
            total_power += j;
        }

        cout << total_power << '\n';
    }

    return 0;
}
