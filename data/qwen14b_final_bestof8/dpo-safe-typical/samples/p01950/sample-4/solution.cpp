#include <bits/stdc++.h>
using namespace std;

const int MAX_N = 100000;
const int INF = 1e9;

int main() {
    int n, m;
    cin >> n >> m;
    
    // Adjacency list
    vector<vector<int>> adj(n);
    for(int i = 0; i < m; ++i) {
        int u, v;
        cin >> u >> v;
        --u; --v; // Convert to 0-based indexing
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    
    // BFS to detect cycles and find the minimum number of iterations
    int min_iterations = 0;
    bool found_cycle = false;
    vector<bool> visited(n, false);
    vector<int> parent(n, -1);
    queue<int> q;
    q.push(0); // Start BFS from vertex 0 (1-based index is 1)
    visited[0] = true;
    
    while(!q.empty()) {
        int size = q.size();
        bool new_nodes_added = false;
        
        for(int i = 0; i < size; ++i) {
            int v = q.front(); q.pop();
            for(int u : adj[v]) {
                if(!visited[u]) {
                    visited[u] = true;
                    q.push(u);
                    parent[u] = v;
                    new_nodes_added = true;
                } else if(parent[v] != u && parent[u] != v) {
                    // Cycle detected
                    found_cycle = true;
                }
            }
        }
        
        if(new_nodes_added) {
            ++min_iterations;
        }
    }
    
    if(found_cycle) {
        cout << -1 << '\n';
    } else {
        cout << min_iterations << '\n';
    }
    
    return 0;
}
