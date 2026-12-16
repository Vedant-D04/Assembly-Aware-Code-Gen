#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

struct Point {
    ll x, y;
};

bool operator<(const Point &p1, const Point &p2) {
    if (p1.x != p2.x) return p1.x < p2.x;
    return p1.y < p2.y;
}

ll H, W, N;
vector<Point> blackCells;

// Count the number of black cells in the 3x3 rectangle with top-left corner at (x, y)
ll countBlackCells(ll x, ll y) {
    ll cnt = 0;
    for (const auto &cell : blackCells) {
        if (cell.x >= x && cell.x <= x + 2 && cell.y >= y && cell.y <= y + 2) {
            cnt++;
        }
    }
    return cnt;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    cin >> H >> W >> N;
    blackCells.resize(N);
    for (ll i = 0; i < N; ++i) {
        cin >> blackCells[i].x >> blackCells[i].y;
    }

    sort(blackCells.begin(), blackCells.end());

    vector<ll> result(10, 0);

    for (ll x = 1; x <= H - 2; ++x) {
        for (ll y = 1; y <= W - 2; ++y) {
            ll blackCnt = countBlackCells(x, y);
            result[blackCnt]++;
        }
    }

    for (ll j = 0; j <= 9; ++j) {
        cout << result[j] << "\n";
    }

    return 0;
}
