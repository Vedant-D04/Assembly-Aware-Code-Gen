#include <iostream>
#include <vector>
#include <unordered_set>
#include <queue>

using namespace std;

int main() {
    int N, M;
    cin >> N >> M;
    
    vector<vector<int>> adj(N + 1);
    for(int i = 0; i < M; ++i) {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    
    unordered_set<int> visited;
    queue<int> current;
    current.push(1);
    visited.insert(1);
    
    int iterations = 0;
    bool found_all = false;
    
    while(!found_all) {
        unordered_set<int> found;
        int size = current.size();
        for(int i = 0; i < size; ++i) {
            int v = current.front();
            current.pop();
            for(int u : adj[v]) {
                if(visited.find(u) == visited.end()) {
                    found.insert(u);
                }
            }
        }
        
        for(int u : found) {
            current.push(u);
            visited.insert(u);
        }
        
        iterations++;
        
        if(current.size() == 0) {
            break;
        }
        
        found_all = (visited.size() == N);
    }
    
    if(found_all) {
        cout << iterations - 1 << endl;
    } else {
        cout << -1 << endl;
    }
    
    return 0;
}
