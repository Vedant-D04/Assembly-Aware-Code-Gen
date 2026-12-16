#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int N;
    cin >> N;
    
    vector<vector<int>> adj(N + 1);
    for(int i = 0; i < N - 1; ++i) {
        int x, y;
        cin >> x >> y;
        adj[x].push_back(y);
        adj[y].push_back(x);
    }
    
    vector<int> size(N + 1, 1);
    vector<bool> visited(N + 1, false);
    
    function<void(int)> dfs = [&](int node) {
        visited[node] = true;
        for(auto &child : adj[node]) {
            if(!visited[child]) {
                dfs(child);
                size[node] += size[child];
            }
        }
    };
    
    dfs(1);
    
    int total_edges = N - 1;
    int edges_in_subtree = size[1] - 1;
    int edges_out_of_subtree = total_edges - edges_in_subtree;
    
    if(edges_out_of_subtree % 2 == 0) {
        cout << "Bob";
    } else {
        cout << "Alice";
    }
    
    return 0;
}
