#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

const int MAXN = 100005;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    ll H, W, N;
    cin >> H >> W >> N;

    if (N == 0) {
        for (int j = 0; j <= 9; ++j) {
            if (j == 0) cout << (H - 2) * (W - 2) << '\n';
            else cout << 0 << '\n';
        }
        return 0;
    }

    vector<pair<ll, ll>> painted(N);
    for (int i = 0; i < N; ++i) {
        cin >> painted[i].first >> painted[i].second;
    }

    sort(painted.begin(), painted.end());

    vector<int> cnt(10, 0);
    for (ll h = 1; h <= H - 2; ++h) {
        for (ll w = 1; w <= W - 2; ++w) {
            int black = 0;
            for (int i = 0; i < N; ++i) {
                if (painted[i].first >= h && painted[i].first <= h + 2 &&
                    painted[i].second >= w && painted[i].second <= w + 2) {
                    ++black;
                }
            }
            ++cnt[black];
        }
    }

    for (int j = 0; j <= 9; ++j) {
        cout << cnt[j] << '\n';
    }

    return 0;
}
