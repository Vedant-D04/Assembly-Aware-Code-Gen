#include <bits/stdc++.h>
using namespace std;

const int MOD = 1e9 + 7;

void dfs(int node, vector<vector<int>> &graph, vector<bool> &visited) {
    visited[node] = true;
    for (int neighbor : graph[node]) {
        if (!visited[neighbor]) {
            dfs(neighbor, graph, visited);
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, M;
    while (cin >> N >> M && (N != 0 || M != 0)) {
        vector<vector<int>> graph(N + 1);
        for (int i = 0; i < M; ++i) {
            int a, b;
            cin >> a >> b;
            graph[a].push_back(b);
            graph[b].push_back(a);
        }

        vector<bool> visited(N + 1, false);
        int component_count = 0;

        for (int i = 1; i <= N; ++i) {
            if (!visited[i]) {
                dfs(i, graph, visited);
                component_count++;
            }
        }

        cout << component_count % MOD << '\n';
    }

    return 0;
}
