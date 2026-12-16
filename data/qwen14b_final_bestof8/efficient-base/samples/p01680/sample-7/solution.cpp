#include <iostream>
#include <vector>
#include <unordered_set>
#include <numeric>

const int MOD = 1e9 + 7;

// Function to perform DFS and find connected components
void dfs(int node, const std::vector<std::vector<int>>& adj, std::vector<bool>& visited, std::unordered_set<int>& component) {
    visited[node] = true;
    component.insert(node);
    for (int neighbor : adj[node]) {
        if (!visited[neighbor]) {
            dfs(neighbor, adj, visited, component);
        }
    }
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int N, M;
    while (true) {
        std::cin >> N >> M;
        if (N == 0 && M == 0) break;

        // Build adjacency list
        std::vector<std::vector<int>> adj(N + 1);
        for (int i = 0; i < M; ++i) {
            int a, b;
            std::cin >> a >> b;
            adj[a].push_back(b);
            adj[b].push_back(a);
        }

        // Find connected components
        std::vector<bool> visited(N + 1, false);
        int num_components = 0;
        for (int i = 1; i <= N; ++i) {
            if (!visited[i]) {
                std::unordered_set<int> component;
                dfs(i, adj, visited, component);
                ++num_components;
            }
        }

        // Calculate the number of essentially different characters
        long long result = 1;
        for (int i = 0; i < num_components; ++i) {
            result = (result * 2) % MOD;
        }

        std::cout << result << '\n';
    }

    return 0;
}
