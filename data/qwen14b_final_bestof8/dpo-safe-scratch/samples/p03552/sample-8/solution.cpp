#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int n;
    long long z,w;
    cin >> n >> z >> w;
    vector<long long> a(n);
    for(auto &x:a) cin >> x;
    
    vector<vector<long long>> dp(n+1,vector<long long>(2,-1));
    
    function<long long(int,bool)> dfs = [&](int idx, bool x_turn){
        if(idx==n) return 0ll;
        if(dp[idx][x_turn]!=-1) return dp[idx][x_turn];
        long long &ans = dp[idx][x_turn];
        ans = -1e18;
        if(x_turn){
            for(int i=idx;i<n;i++){
                long long val = abs(a[i]-w) + dfs(i+1,false);
                ans = max(ans,val);
            }
        }
        else{
            for(int i=idx;i<n;i++){
                long long val = abs(a[i]-z) + dfs(i+1,true);
                ans = min(ans,val);
            }
        }
        return ans;
    };
    
    cout << dfs(0,true) << '\n';
}
