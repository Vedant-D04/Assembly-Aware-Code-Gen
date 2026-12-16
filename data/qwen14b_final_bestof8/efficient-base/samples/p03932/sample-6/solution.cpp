#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

const int MAXN = 200;
ll a[MAXN][MAXN];

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int H, W;
    cin >> H >> W;
    for(int i=0;i<H;i++){
        for(int j=0;j<W;j++){
            cin >> a[i][j];
        }
    }
    ll dp[H][W];
    memset(dp, 0, sizeof(dp));
    dp[0][0] = a[0][0];
    for(int i=1;i<H;i++){
        dp[i][0] = dp[i-1][0] + a[i][0];
    }
    for(int j=1;j<W;j++){
        dp[0][j] = dp[0][j-1] + a[0][j];
    }
    for(int i=1;i<H;i++){
        for(int j=1;j<W;j++){
            dp[i][j] = max(dp[i-1][j], dp[i][j-1]) + a[i][j];
        }
    }
    cout << dp[H-1][W-1] << '\n';
    return 0;
}
