#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

const int MAXN = 200 + 5;
const int INF = 1e9 + 7;

int H, W;
ll c[10][10];
int A[MAXN][MAXN];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> H >> W;
    for (int i = 0; i < 10; ++i) {
        for (int j = 0; j < 10; ++j) {
            cin >> c[i][j];
        }
    }

    for (int i = 1; i <= H; ++i) {
        for (int j = 1; j <= W; ++j) {
            cin >> A[i][j];
        }
    }

    vector<ll> dp(10, INF);
    dp[1] = 0;

    for (int i = 1; i <= H; ++i) {
        vector<ll> new_dp(10, INF);
        for (int j = 1; j <= W; ++j) {
            if (A[i][j] == -1) continue;
            for (int k = 0; k < 10; ++k) {
                new_dp[k] = min(new_dp[k], dp[k] + c[k][A[i][j]]);
            }
        }
        swap(dp, new_dp);
    }

    ll result = *min_element(dp.begin(), dp.end());
    cout << result << '\n';

    return 0;
}
