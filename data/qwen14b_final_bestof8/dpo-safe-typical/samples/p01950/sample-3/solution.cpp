#include <bits/stdc++.h>
using namespace std;

struct Edge {
    int to;
    Edge(int to) : to(to) {}
};

using Graph = vector<vector<Edge>>;

int BFS(const Graph& G, int source) {
    unordered_set<int> visited;
    queue<int> q;
    q.push(source);
    visited.insert(source);
    int iterations = 0;

    while (!q.empty()) {
        int siz = q.size();
        unordered_set<int> found;
        for (int i = 0; i < siz; ++i) {
            int v = q.front(); q.pop();
            for (const auto& edge : G[v]) {
                int u = edge.to;
                if (visited.count(u) == 0 && found.count(u) == 0) {
                    found.insert(u);
                    q.push(u);
                }
            }
        }
        if (found.empty()) break;
        iterations++;
        visited.insert(found.begin(), found.end());
    }

    return visited.size() == G.size() ? iterations : -1;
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
    cout << BFS(G, 0) << '\n';
}
