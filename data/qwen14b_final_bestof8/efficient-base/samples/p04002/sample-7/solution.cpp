#include <cstdio>
#include <vector>
#include <algorithm>

using namespace std;

typedef long long ll;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    ll H, W, N;
    scanf("%lld %lld %lld", &H, &W, &N);

    vector<pair<ll, ll>> blackCells(N);
    for (ll i = 0; i < N; ++i) {
        scanf("%lld %lld", &blackCells[i].first, &blackCells[i].second);
    }

    // Sort black cells for easier processing
    sort(blackCells.begin(), blackCells.end());

    // Initialize counters for each j from 0 to 9
    vector<ll> countJ(10, 0);

    // Iterate over each black cell
    for (const auto& [r, c] : blackCells) {
        // Calculate the number of 3x3 subrectangles containing this cell
        ll left = max(1LL, c - 2);
        ll right = min(W, c + 1);
        ll top = max(1LL, r - 2);
        ll bottom = min(H, r + 1);

        // Number of 3x3 subrectangles containing this cell
        ll numSubrectangles = (right - left + 1) * (bottom - top + 1);

        // Each 3x3 subrectangle containing this cell contributes 1 to the count of j=1
        countJ[1] += numSubrectangles;

        // Subtract the contribution from j=1 to j=2, ..., j=9
        for (int j = 2; j <= 9; ++j) {
            countJ[j] -= countJ[j - 1];
        }
    }

    // Total number of 3x3 subrectangles
    ll totalSubrectangles = (H - 2) * (W - 2);

    // Adjust countJ[0] based on totalSubrectangles and countJ[1]
    countJ[0] = totalSubrectangles - countJ[1];

    // Output the results
    for (int j = 0; j <= 9; ++j) {
        printf("%lld\n", countJ[j]);
    }

    return 0;
}
