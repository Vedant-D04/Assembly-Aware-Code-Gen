#include <iostream>
#include <vector>
#include <map>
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

    // Sort the painted cells by row and then by column
    sort(painted.begin(), painted.end());

    // Initialize counters for the number of 3x3 subrectangles with exactly j black cells
    vector<ll> count(10, 0);

    // Iterate over all possible top-left corners of 3x3 subrectangles
    for (ll r = 1; r <= H - 2; ++r) {
        for (ll c = 1; c <= W - 2; ++c) {
            ll black_count = 0;

            // Count the number of black cells in the current 3x3 subrectangle
            for (const auto& [row, col] : painted) {
                if (r <= row && row <= r + 2 && c <= col && col <= c + 2) {
                    ++black_count;
                }
            }

            // Increment the counter for the number of black cells in this subrectangle
            ++count[black_count];
        }
    }

    // Output the results
    for (ll j = 0; j <= 9; ++j) {
        cout << count[j] << '\n';
    }

    return 0;
}
