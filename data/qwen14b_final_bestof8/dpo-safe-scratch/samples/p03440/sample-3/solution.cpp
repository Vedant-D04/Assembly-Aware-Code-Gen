#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n,m;
    cin >> n >> m;
    vector<int> a(n);
    for(auto &i:a)cin >> i;
    vector<vector<int>> g(n);
    for(int i=0;i<m;++i){
        int u,v;
        cin >> u >> v;
        g[u].emplace_back(v);
        g[v].emplace_back(u);
    }
    vector<bool> vis(n,false);
    function<void(int)> dfs = [&](int u){
        vis[u] = true;
        for(auto v:g[u]){
            if(!vis[v])dfs(v);
        }
    };
    dfs(0);
    int cnt = 0;
    long long ans = 0;
    priority_queue<int,vector<int>,greater<int>> pq;
    for(int i=0;i<n;++i){
        if(vis[i]){
            ++cnt;
        }else{
            pq.push(a[i]);
        }
    }
    if(cnt==n){
        cout << 0;
        return 0;
    }
    if(cnt+n-pq.size()<n){
        cout << "Impossible";
        return 0;
    }
    while(cnt<n){
        int t = pq.top();
        pq.pop();
        ans += t;
        ++cnt;
    }
    cout << ans;
}
