#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n,m;
    cin >> n >> m;
    vector<int> a(n);
    for(auto &x:a) cin >> x;
    vector<vector<int>> g(n);
    for(int i=0;i<m;++i){
        int u,v;
        cin >> u >> v;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    vector<bool> vis(n,false);
    function<void(int)> dfs = [&](int u){
        vis[u] = true;
        for(auto v:g[u]){
            if(!vis[v]) dfs(v);
        }
    };
    int components = 0;
    long long ans = 0;
    priority_queue<int,vector<int>,greater<int>> pq;
    for(int i=0;i<n;++i){
        if(!vis[i]){
            ++components;
            dfs(i);
            pq.push(a[i]);
        }
    }
    if(components == 1){
        cout << 0 << '\n';
        return 0;
    }
    if(components > n-m){
        cout << "Impossible\n";
        return 0;
    }
    --components;
    while(components--){
        ans += pq.top();
        pq.pop();
    }
    cout << ans << '\n';
}
