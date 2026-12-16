#include <iostream>
#include <vector>
#include <queue>
#include <climits>

using namespace std;

struct Edge {
    int u;
    int v;
    int weight;
};

bool bellmanFord(int n, vector<Edge>& edges, vector<int>& dist) {
    // Initialize distances from source to all other vertices as INFINITE
    for (int i = 1; i <= n; ++i) {
        dist[i] = INT_MAX;
    }
    dist[1] = 0;

    // Relax all edges |V| - 1 times. A simple shortest path from src
    // to any other vertex can have at-most |V| - 1 edges
    for (int i = 1; i <= n - 1; ++i) {
        for (const auto& edge : edges) {
            int u = edge.u;
            int v = edge.v;
            int weight = edge.weight;
            if (dist[u] != INT_MAX && dist[u] + weight < dist[v]) {
                dist[v] = dist[u] + weight;
            }
        }
    }

    // Check for negative-weight cycles. The above step guarantees
    // shortest distances if graph doesn't contain negative weight cycle.
    // If we get a shorter path, then there is a cycle.
    for (const auto& edge : edges) {
        int u = edge.u;
        int v = edge.v;
        int weight = edge.weight;
        if (dist[u] != INT_MAX && dist[u] + weight < dist[v]) {
            return false;
        }
    }

    return true;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, M;
    cin >> N >> M;

    vector<Edge> edges;
    for (int i = 0; i < M; ++i) {
        int L, R, D;
        cin >> L >> R >> D;
        edges.emplace_back(Edge{L, R, D});
        edges.emplace_back(Edge{R, L, -D}); // Add reverse edge with negative weight
    }

    vector<int> dist(N + 1, 0);

    if (bellmanFord(N, edges, dist)) {
        cout << "Yes\n";
    } else {
        cout << "No\n";
    }

    return 0;
}
