#include <iostream>
#include <vector>
#include <unordered_set>

using namespace std;

int main() {
    int n, m;
    cin >> n >> m;
    
    vector<vector<int>> adj(n + 1);
    for (int i = 0; i < m; ++i) {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    
    unordered_set<int> current = {1};
    unordered_set<int> visited = {1};
    int iterations = 0;
    
    while (true) {
        unordered_set<int> found;
        for (int v : current) {
            for (int u : adj[v]) {
                if (!visited.count(u)) {
                    found.insert(u);
                }
            }
        }
        
        if (found.empty()) break;
        
        current = found;
        visited.insert(current.begin(), current.end());
        iterations++;
        
        // Check for cycles
        if (iterations >= n) {
            cout << -1 << endl;
            return 0;
        }
    }
    
    cout << iterations << endl;
    return 0;
}
