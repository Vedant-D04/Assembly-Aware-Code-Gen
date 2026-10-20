#include <iostream>
#include <vector>
#include <queue>

using namespace std;

void topologicalSort(int V, vector<vector<int>>& adj) {
    vector<int> inDegree(V, 0);
    
    // Calculate in-degree of each vertex
    for (int i = 0; i < V; ++i) {
        for (int v : adj[i]) {
            inDegree[v]++;
        }
    }
    
    queue<int> q;
    
    // Add all vertices with in-degree 0 to the queue
    for (int i = 0; i < V; ++i) {
        if (inDegree[i] == 0) {
            q.push(i);
        }
    }
    
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        
        cout << u << endl;
        
        // Reduce in-degree of adjacent vertices
        for (int v : adj[u]) {
            if (--inDegree[v] == 0) {
                q.push(v);
            }
        }
    }
}

int main() {
    int V, E;
    cin >> V >> E;
    
    vector<vector<int>> adj(V);
    
    for (int i = 0; i < E; ++i) {
        int s, t;
        cin >> s >> t;
        adj[s].push_back(t);
    }
    
    topologicalSort(V, adj);
    
    return 0;
}
