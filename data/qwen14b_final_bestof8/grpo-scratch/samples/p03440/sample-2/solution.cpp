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

    vector<vector<int>> adj(N);
    for (int i = 0; i < M; ++i) {
        int x, y;
        cin >> x >> y;
        adj[x].push_back(y);
        adj[y].push_back(x);
    }

    vector<bool> visited(N, false);
    vector<int> components;
    vector<int> componentSizes;

    // Find all connected components
    for (int i = 0; i < N; ++i) {
        if (!visited[i]) {
            queue<int> q;
            q.push(i);
            visited[i] = true;
            int size = 0;
            while (!q.empty()) {
                int u = q.front();
                q.pop();
                ++size;
                for (int v : adj[u]) {
                    if (!visited[v]) {
                        visited[v] = true;
                        q.push(v);
                    }
                }
            }
            components.push_back(i);
            componentSizes.push_back(size);
        }
    }

    // If there is only one component, the graph is already connected
    if (components.size() == 1) {
        cout << 0 << endl;
        return 0;
    }

    // If the number of edges is less than N-1, it's impossible to connect the graph
    if (M < N - 1) {
        cout << "Impossible" << endl;
        return 0;
    }

    // Calculate the minimum cost to connect the components
    long long minCost = 0;
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<>> pq;

    for (int comp : components) {
        pq.push({a[comp], comp});
    }

    while (components.size() > 1) {
        auto [minWeight1, node1] = pq.top();
        pq.pop();
        auto [minWeight2, node2] = pq.top();
        pq.pop();

        minCost += minWeight1 + minWeight2;

        components.pop_back();
        components.pop_back();
    }

    cout << minCost << endl;

    return 0;
}
