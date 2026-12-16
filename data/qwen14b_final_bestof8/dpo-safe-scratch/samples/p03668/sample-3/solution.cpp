#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int n;
    cin >> n;
    vector<vector<int>> g(n + 1);
    for(int i=0;i<n-1;i++){
        int u, v;
        cin >> u >> v;
        g[u].emplace_back(v);
        g[v].emplace_back(u);
    }
    
    vector<int> subsize(n + 1, 1);
    function<void(int,int)> dfs = [&](int u, int p){
        for(auto &v : g[u]){
            if(v == p) continue;
            dfs(v, u);
            subsize[u] += subsize[v];
        }
    };
    dfs(1, 0);
    
    int total_edges = n - 1;
    int moves = total_edges / 2;
    if(moves % 2 == 1){
        cout << "Alice";
    }else{
        cout << "Bob";
    }
}
