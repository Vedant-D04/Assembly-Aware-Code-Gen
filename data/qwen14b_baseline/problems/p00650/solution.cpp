#include <iostream>
#include <vector>
#include <queue>
#include <climits>

using namespace std;

struct Edge {
    int to, cost;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    while (true) {
        int n, m;
        cin >> n >> m;
        if (n == 0 && m == 0) break;

        vector<vector<Edge>> graph(n);
        for (int i = 0; i < m; ++i) {
            int X, Y, C;
            cin >> X >> Y >> C;
            graph[X].push_back({Y, C});
        }

        // Initialize distances
        vector<int> dist(n, INT_MAX);
        vector<bool> visited(n, false);
        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<>> pq;

        // Start from room 0
        dist[0] = 0;
        pq.push({0, 0});

        while (!pq.empty()) {
            int u = pq.top().second;
            pq.pop();

            if (visited[u]) continue;
            visited[u] = true;

            for (const auto& edge : graph[u]) {
                int v = edge.to;
                int cost = edge.cost;
                if (dist[v] > dist[u] + cost) {
                    dist[v] = dist[u] + cost;
                    pq.push({dist[v], v});
                }
            }
        }

        // The minimum cost to separate the family is the maximum negative distance
        int min_cost = 0;
        for (int i = 0; i < n; ++i) {
            if (dist[i] < 0) {
                min_cost = max(min_cost, -dist[i]);
            }
        }

        cout << min_cost << '\n';
    }

    return 0;
}
