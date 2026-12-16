#include <bits/stdc++.h>
using namespace std;

#define int long long
#define rep(i,n) for(int i=0;i<(n);i++)

int n, a[5050], b[5050], dp[5050][5050];
pair<int,int> p[5050];

signed main() {
    cin >> n;
    rep(i,n) {
        cin >> a[i] >> b[i];
        p[i] = {a[i] + b[i], i};
    }
    sort(p, p+n);
    memset(dp, 63, sizeof(dp));
    dp[0][0] = 0;
    rep(i,n) rep(j,n) if (dp[i][j] < (1LL << 60)) {
        int id = p[i].second;
        dp[i+1][j] = min(dp[i+1][j], dp[i][j]);
        if (dp[i][j] <= a[id])
            dp[i+1][j+1] = min(dp[i+1][j+1], dp[i][j] + b[id]);
    }
    int res = 0;
    rep(i,n+1) if (dp[n][i] < (1LL << 60)) res = i;
    cout << res << '\n';
}
