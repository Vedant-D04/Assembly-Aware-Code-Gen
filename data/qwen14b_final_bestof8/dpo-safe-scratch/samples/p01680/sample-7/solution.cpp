#include <bits/stdc++.h>
using namespace std;

const int MOD = 1000000007;

// Function to perform DFS and mark visited nodes
void dfs(int u, const vector<vector<int>>& adj, vector<bool>& visited) {
    visited[u] = true;
    for (int v : adj[u]) {
        if (!visited[v]) {
            dfs(v, adj, visited);
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    while (true) {
        int N, M;
        cin >> N >> M;
        if (N == 0 && M == 0) break;

        vector<vector<int>> adj(N + 1);
        for (int i = 0; i < M; ++i) {
            int a, b;
            cin >> a >> b;
            adj[a].push_back(b);
            adj[b].push_back(a);
        }

        vector<bool> visited(N + 1, false);
        int components = 0;

        // Find all connected components
        for (int i = 1; i <= N; ++i) {
            if (!visited[i]) {
                dfs(i, adj, visited);
                ++components;
            }
        }

        // Calculate the number of essentially different characters
        long long result = 1;
        for (int i = 0; i < components; ++i) {
            result = (result * 2) % MOD;
        }

        cout << result << "\n";
    }

    return 0;
}
