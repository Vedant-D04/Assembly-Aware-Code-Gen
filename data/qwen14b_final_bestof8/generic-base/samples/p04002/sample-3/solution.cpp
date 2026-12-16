#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    ll H, W, N;
    cin >> H >> W >> N;

    vector<pair<ll, ll>> painted(N);
    for (ll i = 0; i < N; ++i) {
        cin >> painted[i].first >> painted[i].second;
    }

    sort(painted.begin(), painted.end());

    vector<ll> count(10, 0);

    if (N == 0) {
        ll total_subrectangles = (H - 2) * (W - 2);
        count[0] = total_subrectangles;
        for (ll i = 1; i < 10; ++i) {
            count[i] = 0;
        }
    } else {
        for (ll r = 1; r <= H - 2; ++r) {
            for (ll c = 1; c <= W - 2; ++c) {
                ll black_cells = 0;
                for (const auto& p : painted) {
                    if (p.first >= r && p.first <= r + 2 && p.second >= c && p.second <= c + 2) {
                        ++black_cells;
                    }
                }
                ++count[black_cells];
            }
        }
    }

    for (ll i = 0; i < 10; ++i) {
        cout << count[i] << '\n';
    }

    return 0;
}
