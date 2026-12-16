#include <iostream>
#include <vector>
#include <unordered_set>

using namespace std;

int main() {
    int N, M;
    cin >> N >> M;
    
    vector<vector<int>> adj(N + 1);
    unordered_set<int> visited(N + 1);
    
    for (int i = 0; i < M; ++i) {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    
    unordered_set<int> current = {1};
    int iteration = 0;
    
    while (!current.empty()) {
        unordered_set<int> found;
        
        for (int v : current) {
            for (int u : adj[v]) {
                if (!visited.count(u)) {
                    found.insert(u);
                }
            }
        }
        
        current = found;
        visited.insert(current.begin(), current.end());
        iteration++;
        
        if (current == visited) {
            break;
        }
    }
    
    if (current != visited) {
        cout << -1 << endl;
    } else {
        cout << iteration << endl;
    }
    
    return 0;
}
