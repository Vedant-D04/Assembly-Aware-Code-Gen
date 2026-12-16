#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>

using namespace std;

int main() {
    int N, M;
    cin >> N >> M;

    vector<int> values(N);
    for (int i = 0; i < N; ++i) {
        cin >> values[i];
    }

    vector<vector<int>> adj(N);
    for (int i = 0; i < M; ++i) {
        int x, y;
        cin >> x >> y;
        adj[x].push_back(y);
        adj[y].push_back(x);
    }

    vector<bool> visited(N, false);
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<>> pq;

    // Find the first unvisited node
    int start = -1;
    for (int i = 0; i < N; ++i) {
        if (!visited[i]) {
            start = i;
            break;
        }
    }

    if (start == -1) {
        cout << "0" << endl;
        return 0;
    }

    pq.push({values[start], start});
    visited[start] = true;

    long long total_cost = 0;
    int edges_added = 0;

    while (!pq.empty()) {
        auto [cost, node] = pq.top();
        pq.pop();

        if (visited[node]) continue;

        visited[node] = true;
        total_cost += cost;
        edges_added++;

        for (int neighbor : adj[node]) {
            if (!visited[neighbor]) {
                pq.push({values[neighbor], neighbor});
            }
        }
    }

    // Check if all nodes are visited
    for (bool v : visited) {
        if (!v) {
            cout << "Impossible" << endl;
            return 0;
        }
    }

    // We need N-1 edges to connect N nodes
    if (edges_added < N - 1) {
        cout << "Impossible" << endl;
    } else {
        cout << total_cost << endl;
    }

    return 0;
}
