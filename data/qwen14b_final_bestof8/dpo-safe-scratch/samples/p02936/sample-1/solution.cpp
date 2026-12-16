#include <bits/stdc++.h>
using namespace std;

vector<vector<int>> adj;
vector<int> lazy, ans;
int timer = 0;
vector<int> tin, tout;

void dfs(int v, int p = -1) {
    tin[v] = ++timer;
    for (int u : adj[v]) {
        if (u != p)
            dfs(u, v);
    }
    tout[v] = timer;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int n, q;
    cin >> n >> q;
    
    adj.resize(n + 1);
    tin.resize(n + 1);
    tout.resize(n + 1);
    lazy.resize(n + 1, 0);
    ans.resize(n + 1, 0);
    
    for(int i = 0; i < n - 1; i++){
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    
    dfs(1);
    
    for(int i = 0; i < q; i++){
        int v, x;
        cin >> v >> x;
        lazy[tin[v]] += x;
        if(tout[v] + 1 <= n){
            lazy[tout[v] + 1] -= x;
        }
    }
    
    for(int i = 1; i <= n; i++){
        if(i > 1){
            lazy[i] += lazy[i - 1];
        }
        ans[i] = lazy[i];
    }
    
    for(int i = 1; i <= n; i++){
        cout << ans[i] << (i == n ? "\n" : " ");
    }
    
    return 0;
}
