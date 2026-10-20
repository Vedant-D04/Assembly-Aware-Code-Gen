#include <iostream>
#include <vector>
#include <queue>
#include <climits>

using namespace std;

struct Edge {
    int to;
    int weight;
};

void dijkstra(const vector<vector<Edge>>& graph, int source, vector<int>& distances) {
    int V = graph.size();
    distances.resize(V, INT_MAX);
    distances[source] = 0;

    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<>> pq;
    pq.emplace(0, source);

    while (!pq.empty()) {
        int current_distance = pq.top().first;
        int u = pq.top().second;
        pq.pop();

        if (current_distance > distances[u]) continue;

        for (const auto& edge : graph[u]) {
            int v = edge.to;
            int weight = edge.weight;

            if (distances[u] + weight < distances[v]) {
                distances[v] = distances[u] + weight;
                pq.emplace(distances[v], v);
            }
        }
    }
}

int main() {
    int V, E, r;
    cin >> V >> E >> r;

    vector<vector<Edge>> graph(V);
    for (int i = 0; i < E; ++i) {
        int s, t, d;
        cin >> s >> t >> d;
        graph[s].push_back(Edge{t, d});
    }

    vector<int> distances;
    dijkstra(graph, r, distances);

    for (int i = 0; i < V; ++i) {
        if (distances[i] == INT_MAX) {
            cout << "INF\n";
        } else {
            cout << distances[i] << "\n";
        }
    }

    return 0;
}
