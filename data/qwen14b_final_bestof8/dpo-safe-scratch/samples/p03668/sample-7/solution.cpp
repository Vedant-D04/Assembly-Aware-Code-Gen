#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n;
    cin >> n;
    vector<int> g[n+1];
    for(int i=0;i<n-1;++i){
        int u,v;
        cin >> u >> v;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    bool dp[n+1];
    memset(dp,0,sizeof(dp));
    dp[1] = true;
    function<void(int,int)> dfs = [&](int u,int p){
        for(auto &v:g[u]){
            if(v!=p){
                dfs(v,u);
                dp[u] |= !dp[v];
            }
        }
    };
    dfs(1,-1);
    if(dp[1]){
        cout << "Alice\n";
    }else{
        cout << "Bob\n";
    }
}
