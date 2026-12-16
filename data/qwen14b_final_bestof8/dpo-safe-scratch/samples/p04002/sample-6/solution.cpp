#include <iostream>
#include <vector>

using namespace std;

typedef long long ll;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    ll H, W, N;
    cin >> H >> W >> N;

    vector<ll> a(N + 1), b(N + 1);
    for (ll i = 1; i <= N; ++i) {
        cin >> a[i] >> b[i];
    }

    // Create a grid to mark black cells
    vector<vector<int>> grid(H + 2, vector<int>(W + 2, 0));
    for (ll i = 1; i <= N; ++i) {
        grid[a[i]][b[i]] = 1;
    }

    // Compute prefix sums
    vector<vector<int>> ps(H + 2, vector<int>(W + 2, 0));
    for (ll i = 1; i <= H; ++i) {
        for (ll j = 1; j <= W; ++j) {
            ps[i][j] = ps[i - 1][j] + ps[i][j - 1] - ps[i - 1][j - 1] + grid[i][j];
        }
    }

    // Count the number of 3x3 subrectangles with exactly j black cells
    vector<ll> result(10, 0);
    for (ll i = 1; i <= H - 2; ++i) {
        for (ll j = 1; j <= W - 2; ++j) {
            int count = ps[i + 2][j + 2] - ps[i + 2][j - 1] - ps[i - 1][j + 2] + ps[i - 1][j - 1];
            if (count >= 0 && count <= 9) {
                result[count]++;
            }
        }
    }

    // Output the results
    for (ll j = 0; j < 10; ++j) {
        cout << result[j] << "\n";
    }

    return 0;
}
