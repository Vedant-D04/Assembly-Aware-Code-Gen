#include <iostream>
#include <vector>
#include <queue>
#include <unordered_set>

using namespace std;

int main() {
    int N, M;
    cin >> N >> M;
    
    vector<vector<int>> adj(N + 1);
    unordered_set<int> visited;
    
    // Build adjacency list
    for (int i = 0; i < M; ++i) {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    
    queue<int> q;
    q.push(1); // Start from vertex 1
    
    int iteration = 0;
    while (!q.empty()) {
        int size = q.size();
        
        for (int i = 0; i < size; ++i) {
            int curr = q.front();
            q.pop();
            
            if (visited.find(curr) != visited.end()) continue;
            visited.insert(curr);
            
            for (int next : adj[curr]) {
                q.push(next);
            }
        }
        
        iteration++;
        
        // Check if we have visited all vertices
        bool allVisited = true;
        for (int i = 1; i <= N; ++i) {
            if (visited.find(i) == visited.end()) {
                allVisited = false;
                break;
            }
        }
        
        if (allVisited) {
            cout << iteration << endl;
            return 0;
        }
    }
    
    cout << -1 << endl;
    return 0;
}
