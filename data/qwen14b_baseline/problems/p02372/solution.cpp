#include <iostream>
#include <vector>
#include <queue>

using namespace std;

struct Edge {
    int to;
    int weight;
};

int main() {
    int n;
    cin >> n;

    vector<vector<Edge>> graph(n);
    for (int i = 0; i < n - 1; ++i) {
        int s, t, w;
        cin >> s >> t >> w;
        graph[s].push_back({t, w});
        graph[t].push_back({s, w});
    }

    vector<int> height(n, 0);

    // First BFS to find the farthest node from an arbitrary starting point (node 0)
    queue<pair<int, int>> q;
    vector<bool> visited(n, false);
    q.push({0, 0});
    visited[0] = true;
    int farthest_node = 0;
    int max_distance = 0;

    while (!q.empty()) {
        auto [current, distance] = q.front();
        q.pop();

        if (distance > max_distance) {
            max_distance = distance;
            farthest_node = current;
        }

        for (const auto& edge : graph[current]) {
            if (!visited[edge.to]) {
                visited[edge.to] = true;
                q.push({edge.to, distance + edge.weight});
            }
        }
    }

    // Second BFS to find the height of each node from the farthest node found above
    fill(visited.begin(), visited.end(), false);
    q.push({farthest_node, 0});
    visited[farthest_node] = true;

    while (!q.empty()) {
        auto [current, distance] = q.front();
        q.pop();
        height[current] = distance;

        for (const auto& edge : graph[current]) {
            if (!visited[edge.to]) {
                visited[edge.to] = true;
                q.push({edge.to, distance + edge.weight});
            }
        }
    }

    for (int i = 0; i < n; ++i) {
        cout << height[i] << "\n";
    }

    return 0;
}
