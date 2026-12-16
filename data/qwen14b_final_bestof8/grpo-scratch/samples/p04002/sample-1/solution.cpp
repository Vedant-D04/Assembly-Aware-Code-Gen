#include <iostream>
#include <vector>
#include <unordered_map>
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

    // Sort the painted cells
    sort(painted.begin(), painted.end());

    // Count the number of 3x3 subrectangles containing exactly j black cells
    vector<ll> count(10, 0);

    // Iterate over all possible top-left corners of 3x3 subrectangles
    for (ll i = 1; i <= H - 2; ++i) {
        for (ll j = 1; j <= W - 2; ++j) {
            ll black_count = 0;
            // Check if the center of the 3x3 subrectangle is painted
            if (binary_search(painted.begin(), painted.end(), make_pair(i + 1, j + 1))) {
                ++black_count;
            }
            // Check the other 8 cells in the 3x3 subrectangle
            for (ll di = -1; di <= 1; ++di) {
                for (ll dj = -1; dj <= 1; ++dj) {
                    if (di == 0 && dj == 0) continue;
                    ll ni = i + di;
                    ll nj = j + dj;
                    if (binary_search(painted.begin(), painted.end(), make_pair(ni, nj))) {
                        ++black_count;
                    }
                }
            }
            ++count[black_count];
        }
    }

    // Output the results
    for (ll j = 0; j < 10; ++j) {
        cout << count[j] << "\n";
    }

    return 0;
}
