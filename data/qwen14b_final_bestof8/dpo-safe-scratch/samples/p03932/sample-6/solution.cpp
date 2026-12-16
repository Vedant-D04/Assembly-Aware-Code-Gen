#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

const int MAXN = 200 + 5;
const int INF = 1e9 + 7;

int H, W;
ll a[MAXN][MAXN];
ll dp[MAXN][MAXN];

bool check(int i, int j) {
    return i >= 0 && i < H && j >= 0 && j < W;
}

void solve() {
    cin >> H >> W;
    for (int i = 0; i < H; ++i)
        for (int j = 0; j < W; ++j)
            cin >> a[i][j];

    memset(dp, -INF, sizeof(dp));
    dp[0][0] = 0;

    for (int step = 1; step <= H + W - 2; ++step) {
        for (int i = 0; i < H; ++i) {
            for (int j = 0; j < W; ++j) {
                if (dp[i][j] == -INF) continue;
                if (check(i - 1, j)) dp[i - 1][j] = max(dp[i - 1][j], dp[i][j] + a[i - 1][j]);
                if (check(i + 1, j)) dp[i + 1][j] = max(dp[i + 1][j], dp[i][j] + a[i + 1][j]);
                if (check(i, j - 1)) dp[i][j - 1] = max(dp[i][j - 1], dp[i][j] + a[i][j - 1]);
                if (check(i, j + 1)) dp[i][j + 1] = max(dp[i][j + 1], dp[i][j] + a[i][j + 1]);
            }
        }
    }

    cout << dp[H - 1][W - 1] << endl;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    solve();
    return 0;
}
