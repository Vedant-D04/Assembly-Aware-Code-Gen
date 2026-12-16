#include <bits/stdc++.h>
using namespace std;

const int MOD = 1e9 + 7;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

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

        vector<int> visited(N + 1, 0);
        vector<int> component_sizes;
        int component_count = 0;

        function<void(int)> dfs = [&](int u) {
            visited[u] = component_count;
            for (int v : adj[u]) {
                if (!visited[v]) {
                    dfs(v);
                }
            }
        };

        for (int i = 1; i <= N; ++i) {
            if (!visited[i]) {
                ++component_count;
                dfs(i);
            }
        }

        for (int i = 1; i <= N; ++i) {
            if (visited[i] == component_count) {
                component_sizes.push_back(1);
            }
        }

        long long result = 1;
        for (int size : component_sizes) {
            result = (result * (1LL << size)) % MOD;
        }

        cout << result << '\n';
    }

    return 0;
}
