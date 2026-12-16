#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vector<vector<int>> G(n);
    for (int i = 0; i < m; ++i) {
        int a, b;
        cin >> a >> b;
        --a; --b;
        G[a].push_back(b);
        G[b].push_back(a);
    }

    bitset<100000> visited;
    vector<int> current = {0};
    visited[0] = true;
    int iterations = 0;

    while (true) {
        vector<int> next;
        bool all_visited = true;

        for (int v : current) {
            for (int u : G[v]) {
                if (!visited[u]) {
                    visited[u] = true;
                    next.push_back(u);
                    all_visited = false;
                }
            }
        }

        if (all_visited) break;
        ++iterations;
        current = move(next);
    }

    if (visited.count() == n) {
        cout << iterations << '\n';
    } else {
        cout << -1 << '\n';
    }

    return 0;
}
