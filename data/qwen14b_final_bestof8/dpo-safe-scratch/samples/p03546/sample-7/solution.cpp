#include <bits/stdc++.h>
using namespace std;

int main(){
    int h,w;
    cin >> h >> w;
    vector<vector<int>> cost(10,vector<int>(10,0));
    for(int i=0;i<10;i++)
        for(int j=0;j<10;j++) cin >> cost[i][j];
    vector<vector<int>> grid(h,vector<int>(w,0));
    for(int i=0;i<h;i++)
        for(int j=0;j<w;j++) cin >> grid[i][j];
    int ans = 0;
    for(int i=0;i<h;i++){
        for(int j=0;j<w;j++){
            if(grid[i][j]==-1) continue;
            ans += cost[grid[i][j]][1];
        }
    }
    cout << ans;
}
