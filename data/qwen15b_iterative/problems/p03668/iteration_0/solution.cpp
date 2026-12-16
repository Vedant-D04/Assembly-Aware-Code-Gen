#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

struct Edge {
    int u, v;
};

int main() {
    int n;
    cin >> n;
    vector<Edge> edges(n - 1);
    for (int i = 0; i < n - 1; ++i) {
        cin >> edges[i].u >> edges[i].v;
    }

    // Build adjacency list representation of the tree
    vector<vector<int>> adj(n + 1);
    for (const auto& e : edges) {
        adj[e.u].push_back(e.v);
        adj[e.v].push_back(e.u);
    }

    // Function to check if a node can be removed without disconnecting the tree
    bool canRemove(int node, const vector<vector<int>>& adj) {
        int children = 0;
        for (int child : adj[node]) {
            if (child != 1 && !canRemove(child, adj)) {
                return false;
            }
            children++;
        }
        return children > 1;
    }

    // Check if Alice can win
    for (int i = 0; i < n - 1; ++i) {
        if (!canRemove(edges[i].u, adj) || !canRemove(edges[i].v, adj)) {
            cout << "Alice" << endl;
            return 0;
        }
    }

    cout << "Bob" << endl;
    return 0;
}
