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
        for (ll j = 0; j <= 9; ++j) {
            if (j == 0) {
                count[j] = total_subrectangles;
            }
        }
    } else {
        ll left = 0, right = 0;
        for (ll j = 0; j <= 9; ++j) {
            for (ll x = 1; x <= H - 2; ++x) {
                for (ll y = 1; y <= W - 2; ++y) {
                    while (left < N && painted[left].first < x) ++left;
                    while (right < N && painted[right].first <= x + 2) ++right;
                    ll black_count = 0;
                    for (ll k = left; k < right; ++k) {
                        if (painted[k].second >= y && painted[k].second <= y + 2) {
                            ++black_count;
                        }
                    }
                    if (black_count == j) {
                        ++count[j];
                    }
                }
            }
        }
    }

    for (ll j = 0; j <= 9; ++j) {
        cout << count[j] << '\n';
    }

    return 0;
}
