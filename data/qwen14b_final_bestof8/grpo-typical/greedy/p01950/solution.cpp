#include <bits/stdc++.h>
using namespace std;

template<class T>
struct Edge {
    int to;
    T cost;
    Edge(int to, T cost) : to(to), cost(cost) {}
    operator int() const noexcept { return to; }
};

template<class T>
using WeightedGraph = vector<vector<Edge<T>>>;
using Graph = vector<vector<int>>;

int BFS(const Graph &G, int source) {
    vector<bool> visited(G.size(), false);
    queue<int> que;
    que.push(source);
    visited[source] = true;
    int iterations = 0;
    bool allVisited = false;

    while (!allVisited) {
        int siz = que.size();
        if (siz == 0) break;
        allVisited = true;
        for (int i = 0; i < siz; ++i) {
            int v = que.front(); que.pop();
            for (int to : G[v]) {
                if (!visited[to]) {
                    visited[to] = true;
                    que.push(to);
                    allVisited = false;
                }
            }
        }
        if (!allVisited) ++iterations;
    }

    return allVisited ? iterations : -1;
}

signed main() {
    int n, m;
    cin >> n >> m;
    Graph G(n);
    for (int i = 0; i < m; ++i) {
        int a, b;
        cin >> a >> b; a--; b--;
        G[a].emplace_back(b);
        G[b].emplace_back(a);
    }
    int ans = BFS(G, 0);
    cout << ans << '\n';
}
