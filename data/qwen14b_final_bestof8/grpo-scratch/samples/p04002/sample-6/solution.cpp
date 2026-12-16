#include <iostream>
#include <vector>
#include <unordered_map>

using namespace std;

typedef long long ll;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    ll H, W, N;
    cin >> H >> W >> N;

    // If no cells are painted, all subrectangles are white
    if (N == 0) {
        for (int j = 0; j <= 9; ++j) {
            if (j == 0) {
                cout << ((H - 2) * (W - 2)) << "\n";
            } else {
                cout << "0\n";
            }
        }
        return 0;
    }

    vector<pair<ll, ll>> painted(N);
    for (int i = 0; i < N; ++i) {
        cin >> painted[i].first >> painted[i].second;
    }

    // Sort painted cells by row and then by column
    sort(painted.begin(), painted.end());

    // Count occurrences of each column for each row
    unordered_map<ll, int> col_count[H];
    for (const auto& p : painted) {
        col_count[p.first - 1][p.second - 1]++;
    }

    // Prefix sum for column counts
    for (ll r = 0; r < H; ++r) {
        for (ll c = 1; c < W; ++c) {
            col_count[r][c] += col_count[r][c - 1];
        }
    }

    // Initialize result array
    vector<ll> result(10, 0);

    // Iterate over all possible 3x3 subrectangles
    for (ll r1 = 0; r1 + 2 < H; ++r1) {
        for (ll c1 = 0; c1 + 2 < W; ++c1) {
            ll black_cells = 0;

            // Count black cells in the current 3x3 subrectangle
            for (ll r = r1; r <= r1 + 2; ++r) {
                black_cells += col_count[r][c1 + 2] - (c1 > 0 ? col_count[r][c1 - 1] : 0);
            }

            // Increment the corresponding result count
            result[black_cells]++;
        }
    }

    // Output the results
    for (int j = 0; j <= 9; ++j) {
        cout << result[j] << "\n";
    }

    return 0;
}
