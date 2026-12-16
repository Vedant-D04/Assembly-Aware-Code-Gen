#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int n;
    cin >> n;
    
    vector<vector<int>> adj(n+1);
    for(int i=0;i<n-1;++i){
        int u,v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    
    vector<int> subtree_size(n+1,0);
    function<void(int,int)> dfs = [&](int node, int parent){
        subtree_size[node] = 1;
        for(auto &child : adj[node]){
            if(child == parent) continue;
            dfs(child,node);
            subtree_size[node] += subtree_size[child];
        }
    };
    
    dfs(1,-1);
    
    int total_edges = n-1;
    if(total_edges % 2 == 0){
        cout << "Bob\n";
    } else {
        cout << "Alice\n";
    }
    
    return 0;
}
