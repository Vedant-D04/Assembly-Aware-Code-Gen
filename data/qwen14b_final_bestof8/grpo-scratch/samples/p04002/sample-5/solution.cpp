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

    vector<pair<ll, ll>> black_cells(N);
    for (ll i = 0; i < N; ++i) {
        cin >> black_cells[i].first >> black_cells[i].second;
    }

    // Sort black cells by row, then by column
    sort(black_cells.begin(), black_cells.end());

    vector<ll> result(10, 0);

    // Iterate over all possible 3x3 subrectangles
    for (ll h = 1; h <= H - 2; ++h) {
        for (ll w = 1; w <= W - 2; ++w) {
            ll count = 0;

            // Check if the center of the 3x3 subrectangle is black
            auto it = lower_bound(black_cells.begin(), black_cells.end(), make_pair(h, w));
            if (it != black_cells.end() && it->first == h && it->second == w) {
                count = 1;
            }

            // Check the top-left corner
            if (count < 9) {
                it = lower_bound(black_cells.begin(), black_cells.end(), make_pair(h - 1, w - 1));
                if (it != black_cells.end() && it->first == h - 1 && it->second == w - 1) {
                    ++count;
                }
            }

            // Check the top-middle
            if (count < 9) {
                it = lower_bound(black_cells.begin(), black_cells.end(), make_pair(h - 1, w));
                if (it != black_cells.end() && it->first == h - 1 && it->second == w) {
                    ++count;
                }
            }

            // Check the top-right corner
            if (count < 9) {
                it = lower_bound(black_cells.begin(), black_cells.end(), make_pair(h - 1, w + 1));
                if (it != black_cells.end() && it->first == h - 1 && it->second == w + 1) {
                    ++count;
                }
            }

            // Check the middle-left
            if (count < 9) {
                it = lower_bound(black_cells.begin(), black_cells.end(), make_pair(h, w - 1));
                if (it != black_cells.end() && it->first == h && it->second == w - 1) {
                    ++count;
                }
            }

            // Check the middle-right
            if (count < 9) {
                it = lower_bound(black_cells.begin(), black_cells.end(), make_pair(h, w + 1));
                if (it != black_cells.end() && it->first == h && it->second == w + 1) {
                    ++count;
                }
            }

            // Check the bottom-left corner
            if (count < 9) {
                it = lower_bound(black_cells.begin(), black_cells.end(), make_pair(h + 1, w - 1));
                if (it != black_cells.end() && it->first == h + 1 && it->second == w - 1) {
                    ++count;
                }
            }

            // Check the bottom-middle
            if (count < 9) {
                it = lower_bound(black_cells.begin(), black_cells.end(), make_pair(h + 1, w));
                if (it != black_cells.end() && it->first == h + 1 && it->second == w) {
                    ++count;
                }
            }

            // Check the bottom-right corner
            if (count < 9) {
                it = lower_bound(black_cells.begin(), black_cells.end(), make_pair(h + 1, w + 1));
                if (it != black_cells.end() && it->first == h + 1 && it->second == w + 1) {
                    ++count;
                }
            }

            ++result[count];
        }
    }

    // Output the results
    for (ll j = 0; j < 10; ++j) {
        cout << result[j] << "\n";
    }

    return 0;
}
