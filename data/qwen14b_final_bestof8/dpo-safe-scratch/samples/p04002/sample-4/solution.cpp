#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    ll H, W, N;
    cin >> H >> W >> N;

    set<pair<ll, ll>> black_cells;
    for (ll i = 0; i < N; ++i) {
        ll a, b;
        cin >> a >> b;
        black_cells.insert({a, b});
    }

    vector<ll> count(10, 0);

    // Iterate over all possible top-left corners of 3x3 subrectangles
    for (ll r = 1; r <= H - 2; ++r) {
        for (ll c = 1; c <= W - 2; ++c) {
            int black_count = 0;
            // Check the 9 cells in the 3x3 subrectangle
            for (ll rr = r; rr < r + 3; ++rr) {
                for (ll cc = c; cc < c + 3; ++cc) {
                    if (black_cells.find({rr, cc}) != black_cells.end()) {
                        ++black_count;
                    }
                }
            }
            // Increment the count for the number of black cells found
            if (black_count >= 0 && black_count <= 9) {
                ++count[black_count];
            }
        }
    }

    // Output the results
    for (ll j = 0; j < 10; ++j) {
        cout << count[j] << "\n";
    }

    return 0;
}
