#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

struct Edge {
    int u, v;
};

// Function to check if removing an edge disconnects the tree
bool canDisconnectTree(const vector<vector<int>>& adj, int u, int v) {
    vector<bool> visited(adj.size(), false);
    queue<int> q;
    q.push(u);

    while (!q.empty()) {
        int curr = q.front();
        q.pop();

        visited[curr] = true;

        for (int neighbor : adj[curr]) {
            if (neighbor == v) continue;
            if (!visited[neighbor]) {
                q.push(neighbor);
            }
        }
    }

    // If all nodes except one are visited, the tree is disconnected
    return q.empty();
}

// Main function to determine the winner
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

    // Check if Alice can win
    bool aliceCanWin = true;
    for (int i = 0; i < n - 1; ++i) {
        if (!canDisconnectTree(adj, edges[i].u, edges[i].v)) {
            aliceCanWin = false;
            break;
        }
    }

    if (aliceCanWin) {
        cout << "Alice" << endl;
    } else {
        cout << "Bob" << endl;
    }

    return 0;
}
