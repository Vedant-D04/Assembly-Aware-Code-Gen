#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    ll H, W, N;
    cin >> H >> W >> N;

    vector<pair<ll, ll>> painted(N);
    for (ll i = 0; i < N; ++i) {
        cin >> painted[i].first >> painted[i].second;
    }

    // Count the number of black cells in each row and column
    vector<ll> row_count(H + 1, 0);
    vector<ll> col_count(W + 1, 0);

    for (const auto& p : painted) {
        row_count[p.first]++;
        col_count[p.second]++;
    }

    // Precompute prefix sums for rows and columns
    vector<ll> row_prefix(H + 1, 0);
    vector<ll> col_prefix(W + 1, 0);

    for (ll i = 1; i <= H; ++i) {
        row_prefix[i] = row_prefix[i - 1] + row_count[i];
    }

    for (ll j = 1; j <= W; ++j) {
        col_prefix[j] = col_prefix[j - 1] + col_count[j];
    }

    // Count the number of 3x3 subrectangles with exactly j black cells
    vector<ll> result(10, 0);

    for (ll i = 1; i <= H - 2; ++i) {
        for (ll j = 1; j <= W - 2; ++j) {
            ll black_cells = (row_prefix[i + 2] - row_prefix[i - 1]) +
                            (col_prefix[j + 2] - col_prefix[j - 1]) -
                            (row_count[i] + col_count[j] - (painted.end() != lower_bound(painted.begin(), painted.end(), make_pair(i, j))));

            if (black_cells >= 0 && black_cells <= 9) {
                result[black_cells]++;
            }
        }
    }

    // Output the results
    for (ll j = 0; j < 10; ++j) {
        cout << result[j] << "\n";
    }

    return 0;
}
