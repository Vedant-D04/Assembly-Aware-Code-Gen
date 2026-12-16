#include <bits/stdc++.h>
using namespace std;

template<class T>
struct Edge {
    int from, to;
    T cost;
    Edge(int to, T cost) : to(to), cost(cost) {}
    Edge(int from, int to, T cost) : from(from), to(to), cost(cost) {}
    operator int() const noexcept { return to; }
};

template<class T>
using WeightedGraph = vector<vector<Edge<T>>>;
using Graph = vector<vector<int>>;
template<class T>
using Matrix = vector<vector<T>>;

template<class T = int>
int BFS(const Graph &G, int source = 0) {
    vector<bool> visited(G.size(), false);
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
                    all_visited = false;
                }
            }
        }
        if (all_visited) break;
        ++iterations;
    }
    
    return iterations;
}

signed main() {
    const int INF = 1e9;
    int n, m;
    cin >> n >> m;
    Graph G(n * 2);
    
    for (int i = 0; i < m; ++i) {
        int a, b;
        cin >> a >> b; a--; b--;
        G[a].emplace_back(b + n);
        G[b].emplace_back(a + n);
        G[a + n].emplace_back(b);
        G[b + n].emplace_back(a);
    }
    
    auto iterations = BFS(G);
    if (iterations >= INF) cout << -1 << '\n';
    else cout << iterations << '\n';
}
