#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n, q;
    cin >> n >> q;
    vector<int> adj[n];
    for(int i = 0; i < n-1; ++i){
        int u, v;
        cin >> u >> v;
        --u;--v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    vector<pair<int, int>> queries(q);
    for(int i = 0; i < q; ++i){
        int u, v;
        cin >> u >> v;
        --u;
        queries[i] = {u, v};
    }
    vector<int> tin(n), tout(n), timer;
    function<void(int, int)> dfs = [&](int u, int p){
        tin[u] = timer++;
        for(auto v: adj[u]){
            if(v != p){
                dfs(v, u);
            }
        }
        tout[u] = timer++;
    };
    dfs(0, -1);
    vector<int> bit(timer+1, 0);
    auto add = [&](int idx, int val){
        for(++idx; idx < bit.size(); idx += idx & -idx)
            bit[idx] += val;
    };
    auto sum = [&](int idx){
        int res = 0;
        for(++idx; idx > 0; idx -= idx & -idx)
            res += bit[idx];
        return res;
    };
    for(auto [u, v]: queries){
        add(tin[u]+1, v);
        add(tout[u]+1, -v);
    }
    vector<int> ans(n);
    for(int i = 0; i < n; ++i){
        ans[i] = sum(tin[i]+1);
    }
    for(int i = 0; i < n; ++i){
        cout << ans[i] << (i == n-1 ? "\n": " ");
    }
}
