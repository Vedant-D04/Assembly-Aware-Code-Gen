#include <iostream>
#include <vector>
#include <unordered_map>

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
    
    // Function to compute the size of the subtree rooted at node
    function<int(int, int)> dfs = [&](int node, int parent) {
        int size = 1;
        for(int neighbor : adj[node]) {
            if(neighbor != parent) {
                size += dfs(neighbor, node);
            }
        }
        return size;
    };
    
    // Compute the size of the subtree rooted at vertex 1
    int subtreeSize = dfs(1, -1);
    
    // If the size of the subtree rooted at vertex 1 is odd, Alice wins
    // Otherwise, Bob wins
    if(subtreeSize % 2 == 1) {
        cout << "Alice" << endl;
    } else {
        cout << "Bob" << endl;
    }
    
    return 0;
}
