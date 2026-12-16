#include <bits/stdc++.h>
using namespace std;

const int MOD = 1e9 + 7;

// Function to perform DFS and mark visited nodes
void dfs(int node, vector<vector<int>>& adj, vector<bool>& visited, vector<int>& component) {
    visited[node] = true;
    component.push_back(node);
    for (int neighbor : adj[node]) {
        if (!visited[neighbor]) {
            dfs(neighbor, adj, visited, component);
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int N, M;
    while (cin >> N >> M && (N != 0 || M != 0)) {
        vector<vector<int>> adj(N + 1);
        for (int i = 0; i < M; ++i) {
            int a, b;
            cin >> a >> b;
            adj[a].push_back(b);
            adj[b].push_back(a);
        }

        vector<bool> visited(N + 1, false);
        vector<vector<int>> components;
        for (int i = 1; i <= N; ++i) {
            if (!visited[i]) {
                vector<int> component;
                dfs(i, adj, visited, component);
                components.push_back(component);
            }
        }

        long long result = 1;
        for (const auto& component : components) {
            int size = component.size();
            long long component_result = 1LL << (size - 1);
            component_result %= MOD;
            result *= component_result;
            result %= MOD;
        }

        cout << result << "\n";
    }

    return 0;
}
