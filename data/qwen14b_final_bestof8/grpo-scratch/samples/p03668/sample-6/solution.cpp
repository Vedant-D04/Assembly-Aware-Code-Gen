#include <bits/stdc++.h>
using namespace std;

// Function to determine the winner of the game
string determineWinner(int N, vector<pair<int, int>>& edges) {
    // Create adjacency list for the tree
    vector<vector<int>> adj(N + 1);
    for (auto& edge : edges) {
        adj[edge.first].push_back(edge.second);
        adj[edge.second].push_back(edge.first);
    }

    // Function to count the number of nodes in the subtree rooted at node
    function<int(int, int)> countNodes = [&](int node, int parent) {
        int count = 1;
        for (int neighbor : adj[node]) {
            if (neighbor != parent) {
                count += countNodes(neighbor, node);
            }
        }
        return count;
    };

    // Count the number of nodes in the subtree rooted at vertex 1
    int subtreeSize = countNodes(1, -1);

    // If the number of nodes in the subtree rooted at vertex 1 is odd, Alice wins
    if (subtreeSize % 2 == 1) {
        return "Alice";
    } else {
        return "Bob";
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int N;
    cin >> N;

    vector<pair<int, int>> edges(N - 1);
    for (auto& edge : edges) {
        cin >> edge.first >> edge.second;
    }

    cout << determineWinner(N, edges) << "\n";

    return 0;
}
