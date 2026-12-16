#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>

using namespace std;

struct Edge {
    int u, v;
};

int main() {
    int N, M;
    cin >> N >> M;

    vector<int> a(N);
    for (int i = 0; i < N; ++i) {
        cin >> a[i];
    }

    vector<Edge> edges(M);
    for (int i = 0; i < M; ++i) {
        cin >> edges[i].u >> edges[i].v;
    }

    // Create adjacency list
    vector<vector<int>> adj(N);
    for (const auto& edge : edges) {
        adj[edge.u].push_back(edge.v);
        adj[edge.v].push_back(edge.u);
    }

    // Use BFS to count connected components
    vector<bool> visited(N, false);
    int components = 0;
    for (int i = 0; i < N; ++i) {
        if (!visited[i]) {
            ++components;
            queue<int> q;
            q.push(i);
            visited[i] = true;
            while (!q.empty()) {
                int u = q.front();
                q.pop();
                for (int v : adj[u]) {
                    if (!visited[v]) {
                        visited[v] = true;
                        q.push(v);
                    }
                }
            }
        }
    }

    // If there's only one component, the graph is already connected
    if (components == 1) {
        cout << 0 << endl;
        return 0;
    }

    // We need to add components - 1 edges
    long long min_cost = 0;
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<>> min_heap;
    for (int i = 0; i < N; ++i) {
        if (!visited[i]) {
            min_heap.push({a[i], i});
        }
    }

    if (min_heap.size() < components - 1) {
        cout << "Impossible" << endl;
        return 0;
    }

    for (int i = 0; i < components - 1; ++i) {
        auto [cost, vertex] = min_heap.top();
        min_heap.pop();
        min_cost += cost;
    }

    cout << min_cost << endl;
    return 0;
}
