#include <cstdio>
#include <vector>

using namespace std;

const int MOD = 1000000007;

void dfs(int u, vector<vector<int>> &adj, vector<bool> &visited) {
    visited[u] = true;
    for (int v : adj[u]) {
        if (!visited[v]) {
            dfs(v, adj, visited);
        }
    }
}

int main() {
    int N, M;
    while (scanf("%d %d", &N, &M) == 2 && N != 0 && M != 0) {
        vector<vector<int>> adj(N + 1);
        for (int i = 0; i < M; ++i) {
            int a, b;
            scanf("%d %d", &a, &b);
            adj[a].push_back(b);
            adj[b].push_back(a);
        }

        vector<bool> visited(N + 1, false);
        int components = 0;
        for (int i = 1; i <= N; ++i) {
            if (!visited[i]) {
                dfs(i, adj, visited);
                components++;
            }
        }

        long long result = 1;
        for (int i = 0; i < components; ++i) {
            result = (result * 2) % MOD;
        }

        printf("%lld\n", result);
    }
    return 0;
}
