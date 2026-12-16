#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

const int MAXN = 200;
ll dp[MAXN][MAXN];

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int H, W;
    cin >> H >> W;

    vector<vector<ll>> a(H, vector<ll>(W));
    for(int i=0; i<H; ++i){
        for(int j=0; j<W; ++j){
            cin >> a[i][j];
        }
    }

    // Initialize dp table
    memset(dp, 0, sizeof(dp));

    // Base case
    dp[0][0] = a[0][0];

    // Fill the first row
    for(int j=1; j<W; ++j){
        dp[0][j] = dp[0][j-1] + a[0][j];
    }

    // Fill the first column
    for(int i=1; i<H; ++i){
        dp[i][0] = dp[i-1][0] + a[i][0];
    }

    // Fill the rest of the dp table
    for(int i=1; i<H; ++i){
        for(int j=1; j<W; ++j){
            dp[i][j] = max(dp[i-1][j], dp[i][j-1]) + a[i][j];
        }
    }

    cout << dp[H-1][W-1] << '\n';

    return 0;
}
