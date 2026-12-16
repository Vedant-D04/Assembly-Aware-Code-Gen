#include <bits/stdc++.h>
using namespace std;

#define INF 1e18

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int h,w;
    cin >> h >> w;
    
    vector<vector<int>> a(h,vector<int>(w));
    for(int i=0;i<h;i++){
        for(int j=0;j<w;j++){
            cin >> a[i][j];
        }
    }
    
    vector<vector<int>> dp(h,vector<int>(w,-INF));
    dp[0][0] = a[0][0];
    
    for(int i=0;i<h+w-2;i++){
        vector<vector<int>> ndp(h,vector<int>(w,-INF));
        for(int x=0;x<h;x++){
            for(int y=0;y<w;y++){
                if(dp[x][y]==-INF) continue;
                if(x+1<h){
                    ndp[x+1][y] = max(ndp[x+1][y],dp[x][y]+a[x+1][y]);
                }
                if(y+1<w){
                    ndp[x][y+1] = max(ndp[x][y+1],dp[x][y]+a[x][y+1]);
                }
                if(x-1>=0){
                    ndp[x-1][y] = max(ndp[x-1][y],dp[x][y]+a[x-1][y]);
                }
                if(y-1>=0){
                    ndp[x][y-1] = max(ndp[x][y-1],dp[x][y]+a[x][y-1]);
                }
            }
        }
        swap(dp,ndp);
    }
    
    cout << dp[h-1][w-1] << endl;
}
