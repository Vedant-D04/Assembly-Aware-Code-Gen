#include <bits/stdc++.h>
using namespace std;

using Graph = vector<vector<int>>;

int BFS(const Graph &G, int source = 0) {
    int n = G.size();
    vector<bool> visited(n, false);
    queue<int> que;
    que.push(source);
    visited[source] = true;
    int iterations = 0;

    while (!que.empty()) {
        int siz = que.size();
        bool all_visited = true;
        for (int i = 0; i < siz; ++i) {
            int v = que.front(); que.pop();
            for (int to : G[v]) {
                if (!visited[to]) {
                    visited[to] = true;
                    que.push(to);
                }
            }
        }
        iterations++;
        for (int i = 0; i < n; ++i) {
            if (!visited[i]) {
                all_visited = false;
                break;
            }
        }
        if (all_visited) break;
    }

    for (int i = 0; i < n; ++i) {
        if (!visited[i]) return -1;
    }
    return iterations;
}

int main() {
    int n, m;
    cin >> n >> m;
    Graph G(n);
    for (int i = 0; i < m; ++i) {
        int a, b;
        cin >> a >> b; --a; --b;
        G[a].emplace_back(b);
        G[b].emplace_back(a);
    }
    int result = BFS(G);
    cout << result << '\n';
}
