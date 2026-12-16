#include <iostream>
#include <queue>
#include <cstring>

const int INF = 1e9;

int main() {
    int n, m;
    std::cin >> n >> m;

    // Create adjacency list with fixed size
    int G[n][n];
    memset(G, 0, sizeof(G));

    for(int i = 0; i < m; ++i) {
        int a, b;
        std::cin >> a >> b;
        a--; b--;
        G[a][b] = 1;
        G[b][a] = 1;
    }

    int dist[n];
    bool visited[n];

    // Initialize BFS
    memset(dist, -1, sizeof(dist));
    memset(visited, false, sizeof(visited));
    std::queue<int> que;
    dist[0] = 0;
    que.push(0);
    visited[0] = true;

    int iterations = 0;
    while(!que.empty()) {
        int siz = que.size();
        for(int i = 0; i < siz; ++i) {
            int v = que.front(); que.pop();
            for(int u = 0; u < n; ++u) {
                if(G[v][u] && !visited[u]) {
                    dist[u] = dist[v] + 1;
                    que.push(u);
                    visited[u] = true;
                }
            }
        }
        iterations++;
    }

    bool infinite_loop = false;
    for(int i = 0; i < n; ++i) {
        if(dist[i] == -1) {
            infinite_loop = true;
            break;
        }
    }

    if(infinite_loop) {
        std::cout << -1 << '\n';
    } else {
        int max_dist = 0;
        for(int i = 0; i < n; ++i) {
            max_dist = std::max(max_dist, dist[i]);
        }
        std::cout << max_dist - 1 << '\n';
    }

    return 0;
}
