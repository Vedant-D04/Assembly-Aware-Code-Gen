#include <iostream>
#include <vector>
#include <unordered_map>
#include <algorithm>

using namespace std;

typedef long long ll;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    ll H, W, N;
    cin >> H >> W >> N;

    vector<pair<ll, ll>> painted(N);
    for (auto &p : painted) cin >> p.first >> p.second;

    sort(painted.begin(), painted.end());

    vector<ll> count(10, 0);
    unordered_map<ll, ll> row_count;

    for (ll i = 0; i <= H - 3; ++i) {
        row_count.clear();
        for (ll j = 0; j < N; ++j) {
            if (painted[j].first < i + 3) {
                ++row_count[painted[j].second];
            } else {
                break;
            }
        }

        for (ll j = 0; j <= W - 3; ++j) {
            ll black_cells = 0;
            for (const auto &[col, cnt] : row_count) {
                if (col >= j + 1 && col <= j + 3) {
                    black_cells += cnt;
                }
            }
            ++count[black_cells];
        }
    }

    for (ll j = 0; j < 10; ++j) {
        cout << count[j] << '\n';
    }

    return 0;
}
