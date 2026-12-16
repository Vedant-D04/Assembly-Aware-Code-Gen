#include <iostream>
#include <vector>
#include <unordered_map>
#include <unordered_set>

using namespace std;

int main() {
    int N, M;
    cin >> N >> M;

    // Create a graph to represent the constraints
    vector<vector<pair<int, int>>> graph(N + 1);
    vector<int> in_degree(N + 1, 0);

    for (int i = 0; i < M; ++i) {
        int L, R, D;
        cin >> L >> R >> D;
        graph[L].emplace_back(R, D);
        in_degree[R]++;
    }

    // Topological sort using Kahn's algorithm
    vector<int> topo_order;
    vector<bool> visited(N + 1, false);

    for (int i = 1; i <= N; ++i) {
        if (in_degree[i] == 0 && !visited[i]) {
            topo_order.push_back(i);
            visited[i] = true;
        }
    }

    for (int i = 0; i < topo_order.size(); ++i) {
        int node = topo_order[i];
        for (auto [neighbor, dist] : graph[node]) {
            in_degree[neighbor]--;
            if (in_degree[neighbor] == 0 && !visited[neighbor]) {
                topo_order.push_back(neighbor);
                visited[neighbor] = true;
            }
        }
    }

    // Check if the graph is a valid directed acyclic graph (DAG)
    if (topo_order.size() != N) {
        cout << "No" << endl;
        return 0;
    }

    // Create a new graph for cycle detection
    vector<vector<pair<int, int>>> new_graph(N + 1);
    for (int i = 1; i <= N; ++i) {
        for (auto [neighbor, dist] : graph[i]) {
            new_graph[i].emplace_back(neighbor, dist);
        }
    }

    // Use DFS to detect cycles
    vector<bool> visiting(N + 1, false);
    vector<bool> visited(N + 1, false);

    function<bool(int)> dfs = [&](int node) -> bool {
        if (visiting[node]) {
            return true; // Cycle detected
        }
        if (visited[node]) {
            return false; // Already processed
        }

        visiting[node] = true;
        visited[node] = true;

        for (auto [neighbor, dist] : new_graph[node]) {
            if (dfs(neighbor)) {
                return true; // Cycle detected in the neighbor
            }
        }

        visiting[node] = false;
        return false;
    };

    for (int i = 1; i <= N; ++i) {
        if (dfs(i)) {
            cout << "No" << endl;
            return 0;
        }
    }

    cout << "Yes" << endl;
    return 0;
}
