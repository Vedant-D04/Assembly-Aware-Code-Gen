#include <iostream>
#include <vector>
#include <queue>
#include <unordered_set>

using namespace std;

struct Edge {
    int to;
    Edge(int to) : to(to) {}
};

using Graph = vector<vector<Edge>>;

int BFS(const Graph& G, int source = 0) {
    int n = G.size();
    vector<bool> visited(n, false);
    queue<int> que;
    unordered_set<int> current;
    
    visited[source] = true;
    current.insert(source);
    que.push(source);
    
    int iterations = 0;
    bool all_visited = false;
    
    while (!all_visited) {
        int siz = que.size();
        unordered_set<int> found;
        all_visited = true;
        
        for (int i = 0; i < siz; ++i) {
            int v = que.front(); que.pop();
            for (const auto& edge : G[v]) {
                int to = edge.to;
                if (!visited[to]) {
                    visited[to] = true;
                    found.insert(to);
                    que.push(to);
                    all_visited = false;
                }
            }
        }
        
        if (!all_visited) {
            current = move(found);
            ++iterations;
        }
    }
    
    return iterations;
}

int main() {
    int n, m;
    cin >> n >> m;
    Graph G(n);
    for (int i = 0; i < m; ++i) {
        int a, b;
        cin >> a >> b; a--; b--;
        G[a].emplace_back(b);
        G[b].emplace_back(a);
    }
    
    int ans = BFS(G);
    if (ans == -1) cout << -1 << '\n';
    else cout << ans << '\n';
    
    return 0;
}
