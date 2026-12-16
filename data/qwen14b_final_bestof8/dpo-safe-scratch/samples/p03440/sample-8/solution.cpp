#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int n,m;
    cin >> n >> m;
    
    vector<ll> a(n);
    for(auto &x:a) cin >> x;
    
    vector<vector<int>> g(n);
    for(int i=0;i<m;++i){
        int u,v;
        cin >> u >> v;
        --u,--v;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    
    vector<bool> visited(n,false);
    vector<ll> min_cost(n,LLONG_MAX);
    
    function<void(int)> dfs = [&](int u){
        visited[u] = true;
        for(auto v:g[u]){
            if(!visited[v]){
                dfs(v);
                min_cost[u] = min(min_cost[u],min_cost[v]);
            }
        }
    };
    
    for(int i=0;i<n;++i){
        if(!visited[i]){
            min_cost[i] = a[i];
            dfs(i);
        }
    }
    
    sort(begin(min_cost),end(min_cost));
    
    ll ans = 0;
    int components = count(begin(visited),end(visited),true);
    
    if(components == 1){
        cout << "0\n";
        return 0;
    }
    
    if(components > n - m){
        cout << "Impossible\n";
        return 0;
    }
    
    for(int i=0;i<components-1;++i){
        ans += min_cost[i];
    }
    
    cout << ans << "\n";
}
