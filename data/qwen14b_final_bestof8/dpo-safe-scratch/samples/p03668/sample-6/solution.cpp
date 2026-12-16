#include <bits/stdc++.h>
using namespace std;

// Function to find the depth of each node in the tree
void dfs(int u, int p, vector<vector<int>> &adj, vector<int> &depth) {
    depth[u] = depth[p] + 1;
    for (int v : adj[u]) {
        if (v != p) {
            dfs(v, u, adj, depth);
        }
    }
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n;
    cin >> n;
    vector<vector<int>> adj(n+1);
    for(int i=0;i<n-1;i++){
        int u,v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    vector<int> depth(n+1,0);
    dfs(1,0,adj,depth);
    int max_depth = *max_element(depth.begin()+1,depth.end());
    int count = 0;
    for(int i=1;i<=n;i++){
        if(depth[i]==max_depth){
            count++;
        }
    }
    if(count%2==0){
        cout << "Bob" << endl;
    }else{
        cout << "Alice" << endl;
    }
}
