#include <bits/stdc++.h>
using namespace std;

const int MAX_N = 100000 + 5;
const int MAX_M = 100000 + 5;
int adj[MAX_N][MAX_M];
int deg[MAX_N];

void addEdge(int u, int v) {
    adj[u][deg[u]++] = v;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int n, m;
    cin >> n >> m;

    memset(deg, 0, sizeof(deg));
    for (int i = 0; i < m; ++i) {
        int u, v;
        cin >> u >> v;
        --u; --v;
        addEdge(u, v);
        addEdge(v, u);
    }

    bool visited[n];
    memset(visited, 0, sizeof(visited));

    int current[n], found[n];
    int current_size = 1, found_size = 0;
    current[0] = 0;
    visited[0] = true;
    int iterations = 0;

    while (true) {
        for (int i = 0; i < current_size; ++i) {
            int v = current[i];
            for (int j = 0; j < deg[v]; ++j) {
                int u = adj[v][j];
                if (!visited[u]) {
                    visited[u] = true;
                    found[found_size++] = u;
                }
            }
        }

        if (found_size == 0) break;

        // Check if all vertices are visited
        bool all_visited = true;
        for (int i = 0; i < n; ++i) {
            if (!visited[i]) {
                all_visited = false;
                break;
            }
        }

        if (all_visited) {
            cout << iterations << '\n';
            return 0;
        }

        // Prepare for the next iteration
        swap(current_size, found_size);
        swap(current, found);
        iterations++;
        found_size = 0;
    }

    cout << -1 << '\n';
    return 0;
}
