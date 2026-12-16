#include <iostream>
#include <vector>
#include <map>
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
    map<ll, ll> row_count;
    map<ll, ll> col_count;
    for (const auto& p : painted) {
        row_count[p.first]++;
        col_count[p.second]++;
    }

    // Calculate the number of 3x3 subrectangles containing exactly j black cells
    vector<ll> result(10, 0);

    // Iterate over all possible top-left corners of 3x3 subrectangles
    for (ll r = 1; r <= H - 2; ++r) {
        for (ll c = 1; c <= W - 2; ++c) {
            ll black_cells = 0;

            // Check the number of black cells in the current 3x3 subrectangle
            for (ll rr = r; rr < r + 3; ++rr) {
                for (ll cc = c; cc < c + 3; ++cc) {
                    if (row_count[rr] > 0 && col_count[cc] > 0) {
                        black_cells++;
                    }
                }
            }

            // Increment the count for the number of black cells found
            result[black_cells]++;
        }
    }

    // Output the results
    for (ll j = 0; j < 10; ++j) {
        cout << result[j] << "\n";
    }

    return 0;
}
