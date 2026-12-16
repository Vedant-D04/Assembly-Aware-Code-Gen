#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

const int MAXN = 200;
int H, W;
ll a[MAXN][MAXN];
ll dp[MAXN][MAXN];

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    cin >> H >> W;
    for(int i=0;i<H;i++){
        for(int j=0;j<W;j++){
            cin >> a[i][j];
        }
    }
    
    // Initialize dp array
    for(int i=0;i<H;i++){
        for(int j=0;j<W;j++){
            dp[i][j] = -1;
        }
    }
    
    // Base case
    dp[0][0] = a[0][0];
    
    // Fill dp table
    for(int k=1;k<=H+W-2;k++){
        for(int i=0;i<H;i++){
            for(int j=0;j<W;j++){
                if(i+j != k) continue;
                if(i > 0) dp[i][j] = max(dp[i][j], dp[i-1][j] + a[i][j]);
                if(j > 0) dp[i][j] = max(dp[i][j], dp[i][j-1] + a[i][j]);
            }
        }
    }
    
    cout << dp[H-1][W-1] << '\n';
    
    return 0;
}
