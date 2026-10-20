#include <bits/stdc++.h>
using namespace std;

vector<vector<int>> adj;
vector<bool> visited;
int max_length = 0;

void dfs(int node, int length) {
    visited[node] = true;
    max_length = max(max_length, length);
    for (int neighbor : adj[node]) {
        if (!visited[neighbor]) {
            dfs(neighbor, length + 1);
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;
    adj.resize(N + 1);
    visited.resize(N + 1, false);

    for (int i = 0; i < N - 1; ++i) {
        int p, q;
        cin >> p >> q;
        adj[p].push_back(q);
        adj[q].push_back(p);
    }

    // Find the farthest node from an arbitrary starting point (node 1)
    dfs(1, 0);
    int farthest_node = 0;
    for (int i = 1; i <= N; ++i) {
        if (visited[i] && max_length == 0) {
            farthest_node = i;
            break;
        }
    }
    fill(visited.begin(), visited.end(), false);

    // Perform DFS again from the farthest node to find the diameter of the tree
    dfs(farthest_node, 0);

    cout << max_length << "\n";

    return 0;
}
