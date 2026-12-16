#include <iostream>
#include <vector>

using namespace std;

vector<vector<int>> adj;
vector<int> subtree_sizes;
vector<bool> visited;

void dfs(int node) {
    visited[node] = true;
    subtree_sizes[node] = 1;
    for (int child : adj[node]) {
        if (!visited[child]) {
            dfs(child);
            subtree_sizes[node] += subtree_sizes[child];
        }
    }
}

int main() {
    int N;
    cin >> N;
    adj.resize(N + 1);
    subtree_sizes.resize(N + 1, 0);
    visited.resize(N + 1, false);

    for (int i = 0; i < N - 1; ++i) {
        int x, y;
        cin >> x >> y;
        adj[x].push_back(y);
        adj[y].push_back(x);
    }

    // Start DFS from vertex 1
    dfs(1);

    int total_subtrees = N - 1; // Total edges in a tree with N vertices
    int odd_subtrees = 0;

    for (int i = 2; i <= N; ++i) {
        if (subtree_sizes[i] % 2 == 1) {
            odd_subtrees++;
        }
    }

    // Alice wins if the number of odd-sized subtrees is odd
    if (odd_subtrees % 2 == 1) {
        cout << "Alice" << endl;
    } else {
        cout << "Bob" << endl;
    }

    return 0;
}
