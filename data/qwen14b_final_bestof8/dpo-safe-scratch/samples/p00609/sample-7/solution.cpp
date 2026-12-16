#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const int MAXN = 1e5 + 5;

struct Point {
    int x, y;
};

bool cmp(Point a, Point b) {
    return a.x < b.x;
}

ll countInRange(int n, Point p[], Point s[], int r) {
    ll cnt = 0;
    sort(p, p + n, cmp);
    for (int i = 0; i < n; ++i) {
        int l = 0, r = n - 1;
        while (l < r) {
            int mid = (l + r + 1) >> 1;
            if (p[mid].x <= p[i].x + 2 * r) l = mid;
            else r = mid - 1;
        }
        for (int j = i; j <= l; ++j) {
            if ((p[j].x - p[i].x) * (p[j].x - p[i].x) + (p[j].y - p[i].y) * (p[j].y - p[i].y) <= 4LL * r * r)
                ++cnt;
        }
    }
    return cnt;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    int AN, BN, R;
    while (cin >> AN >> BN >> R) {
        if (AN == 0 && BN == 0) break;
        Point A[MAXN], B[MAXN];
        for (int i = 0; i < AN; ++i) cin >> A[i].x >> A[i].y;
        for (int i = 0; i < BN; ++i) cin >> B[i].x >> B[i].y;
        cout << countInRange(AN, A, B, R) << '\n';
    }
    return 0;
}
