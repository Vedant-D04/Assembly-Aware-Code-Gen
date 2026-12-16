#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

typedef long long ll;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    ll H, W, N;
    cin >> H >> W >> N;

    // Since the grid is large, we need to handle the constraints carefully.
    // We'll use a sparse representation for the black cells.
    vector<pair<ll, ll>> black_cells(N);
    for (ll i = 0; i < N; ++i) {
        cin >> black_cells[i].first >> black_cells[i].second;
    }

    // Sort the black cells to facilitate prefix sum calculation
    sort(black_cells.begin(), black_cells.end());

    // Initialize counters for the number of subrectangles with exactly j black cells
    vector<ll> count(10, 0);

    // Iterate over all possible 3x3 subrectangles
    for (ll r1 = 1; r1 <= H - 2; ++r1) {
        for (ll c1 = 1; c1 <= W - 2; ++c1) {
            ll r2 = r1 + 2;
            ll c2 = c1 + 2;

            // Count the number of black cells in the current 3x3 subrectangle
            ll black_count = 0;
            for (const auto& cell : black_cells) {
                if (cell.first >= r1 && cell.first <= r2 && cell.second >= c1 && cell.second <= c2) {
                    ++black_count;
                }
            }

            // Increment the counter for the current black count
            ++count[black_count];
        }
    }

    // Output the results
    for (const auto& c : count) {
        cout << c << '\n';
    }

    return 0;
}
