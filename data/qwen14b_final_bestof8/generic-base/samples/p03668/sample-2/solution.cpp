#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n;
    cin >> n;
    vector<int> depth(n+1, 0);
    vector<vector<int>> adj(n+1);
    for(int i=0;i<n-1;++i){
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    function<void(int,int)> dfs = [&](int node, int parent){
        depth[node] = depth[parent] + 1;
        for(auto &child:adj[node]){
            if(child == parent) continue;
            dfs(child, node);
        }
    };
    dfs(1,0);
    int max_depth = *max_element(depth.begin()+1, depth.end());
    cout << (max_depth % 2 ? "Alice" : "Bob") << endl;
}
