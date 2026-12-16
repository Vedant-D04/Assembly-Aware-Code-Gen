#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

const int MAXN = 200;
const int INF = 1e9;

int c[10][10];
int A[MAXN][MAXN];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int H, W;
    cin >> H >> W;

    for (int i = 0; i < 10; ++i)
        for (int j = 0; j < 10; ++j)
            cin >> c[i][j];

    for (int i = 0; i < H; ++i)
        for (int j = 0; j < W; ++j)
            cin >> A[i][j];

    vector<ll> dp(10, INF);
    dp[1] = 0;

    for (int i = 0; i < H; ++i) {
        vector<ll> new_dp(10, INF);
        for (int j = 0; j < W; ++j) {
            if (A[i][j] == -1)
                continue;
            vector<ll> tmp(10, INF);
            for (int k = 0; k < 10; ++k)
                for (int l = 0; l < 10; ++l)
                    tmp[l] = min(tmp[l], dp[k] + c[k][l]);
            swap(new_dp, tmp);
        }
        swap(dp, new_dp);
    }

    ll ans = INF;
    for (int i = 0; i < 10; ++i)
        ans = min(ans, dp[i]);

    cout << ans << '\n';

    return 0;
}
