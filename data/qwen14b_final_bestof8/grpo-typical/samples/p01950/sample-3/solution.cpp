#include <bits/stdc++.h>
using namespace std;

constexpr int MAX_N = 200000;
constexpr int INF = 1e9;

int adj[MAX_N][MAX_N];
int visited[MAX_N];
int current[MAX_N];
int next_current[MAX_N];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    // Initialize adjacency matrix
    memset(adj, 0, sizeof(adj));
    for (int i = 0; i < m; ++i) {
        int u, v;
        cin >> u >> v;
        u--; v--;
        adj[u][v] = 1;
        adj[v][u] = 1;
    }

    // Initialize BFS
    memset(visited, 0, sizeof(visited));
    memset(current, 0, sizeof(current));
    memset(next_current, 0, sizeof(next_current));

    int current_size = 1;
    current[0] = 0;
    visited[0] = 1;
    int iterations = 0;

    while (true) {
        bool all_visited = true;
        int next_size = 0;

        for (int i = 0; i < current_size; ++i) {
            int v = current[i];
            for (int u = 0; u < n; ++u) {
                if (adj[v][u] && !visited[u]) {
                    visited[u] = 1;
                    next_current[next_size++] = u;
                    all_visited = false;
                }
            }
        }

        if (all_visited) break;
        iterations++;

        // Swap current and next_current
        swap(current_size, next_size);
        swap(current, next_current);

        // Check if all vertices are visited
        if (current_size == n) break;
    }

    if (iterations >= INF) {
        cout << -1 << '\n';
    } else {
        cout << iterations << '\n';
    }

    return 0;
}
