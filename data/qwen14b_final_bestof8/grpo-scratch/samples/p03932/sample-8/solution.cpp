#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

const int MAXN = 205;
const ll INF = 1e18;

ll dp[MAXN][MAXN][MAXN];
int grid[MAXN][MAXN];

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int H, W;
    cin >> H >> W;
    
    for(int i=0; i<H; ++i){
        for(int j=0; j<W; ++j){
            cin >> grid[i][j];
        }
    }
    
    // Initialize DP table with -INF
    for(int i=0; i<MAXN; ++i){
        for(int j=0; j<MAXN; ++j){
            for(int k=0; k<MAXN; ++k){
                dp[i][j][k] = -INF;
            }
        }
    }
    
    // Starting point
    dp[0][0][0] = grid[0][0];
    
    // Fill the DP table
    for(int i=0; i<H; ++i){
        for(int j=0; j<H; ++j){
            for(int k=0; k<W; ++k){
                if(dp[i][j][k] == -INF) continue;
                
                // Move Sigma down
                if(i+1 < H) dp[i+1][j][k] = max(dp[i+1][j][k], dp[i][j][k] + grid[i+1][k]);
                
                // Move Sugim down
                if(j+1 < H) dp[i][j+1][k] = max(dp[i][j+1][k], dp[i][j][k] + grid[j+1][k]);
                
                // Move Sigma right
                if(k+1 < W) dp[i][j][k+1] = max(dp[i][j][k+1], dp[i][j][k] + grid[i][k+1]);
                
                // Move Sugim right
                if(k+1 < W) dp[i][j][k+1] = max(dp[i][j][k+1], dp[i][j][k] + grid[j][k+1]);
            }
        }
    }
    
    // The answer is the maximum value in dp[H-1][W-1][W-1]
    ll ans = -INF;
    for(int i=0; i<H; ++i){
        for(int j=0; j<H; ++j){
            ans = max(ans, dp[i][j][W-1]);
        }
    }
    
    cout << ans << "\n";
    
    return 0;
}
