#include <iostream>
#include <vector>
#include <climits>

using namespace std;

int main() {
    int n;
    cin >> n;
    
    vector<vector<int>> graph(n, vector<int>(n));
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            cin >> graph[i][j];
        }
    }
    
    vector<int> key(n, INT_MAX);
    vector<bool> mstSet(n, false);
    vector<int> parent(n, -1);
    
    key[0] = 0;
    parent[0] = -1;
    
    for (int count = 0; count < n - 1; ++count) {
        int u = -1;
        for (int v = 0; v < n; ++v) {
            if (!mstSet[v] && (u == -1 || key[v] < key[u])) {
                u = v;
            }
        }
        
        mstSet[u] = true;
        
        for (int v = 0; v < n; ++v) {
            if (graph[u][v] != -1 && !mstSet[v] && graph[u][v] < key[v]) {
                parent[v] = u;
                key[v] = graph[u][v];
            }
        }
    }
    
    int mstWeight = 0;
    for (int i = 1; i < n; ++i) {
        mstWeight += graph[i][parent[i]];
    }
    
    cout << mstWeight << endl;
    
    return 0;
}
