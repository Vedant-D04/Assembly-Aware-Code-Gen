#include <cstdio>
#include <vector>

const int MOD = 1000000007;

void dfs(int u, const std::vector<std::vector<int>>& adj, std::vector<bool>& visited, int& component_size) {
    visited[u] = true;
    ++component_size;
    for (int v : adj[u]) {
        if (!visited[v]) {
            dfs(v, adj, visited, component_size);
        }
    }
}

int main() {
    int N, M;
    while (true) {
        scanf("%d %d", &N, &M);
        if (N == 0 && M == 0) break;

        std::vector<std::vector<int>> adj(N + 1);
        for (int i = 0; i < M; ++i) {
            int a, b;
            scanf("%d %d", &a, &b);
            adj[a].push_back(b);
            adj[b].push_back(a);
        }

        std::vector<bool> visited(N + 1, false);
        long long result = 1;
        for (int i = 1; i <= N; ++i) {
            if (!visited[i]) {
                int component_size = 0;
                dfs(i, adj, visited, component_size);
                long long component_count = 1;
                for (int j = 0; j < component_size; ++j) {
                    component_count = (component_count * 2) % MOD;
                }
                result = (result + component_count) % MOD;
            }
        }

        printf("%lld\n", result);
    }

    return 0;
}
