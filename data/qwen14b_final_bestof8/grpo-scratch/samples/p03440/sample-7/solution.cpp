#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>

using namespace std;

int main() {
    int N, M;
    cin >> N >> M;

    vector<int> a(N);
    for (int &value : a) {
        cin >> value;
    }

    vector<vector<int>> adj(N);
    for (int i = 0; i < M; ++i) {
        int x, y;
        cin >> x >> y;
        adj[x].push_back(y);
        adj[y].push_back(x);
    }

    // Use BFS to check connectivity and find components
    vector<bool> visited(N, false);
    vector<int> component_size(N, 0);
    int components = 0;
    long long total_cost = 0;

    for (int start = 0; start < N; ++start) {
        if (!visited[start]) {
            ++components;
            queue<int> q;
            q.push(start);
            visited[start] = true;
            int current_size = 0;
            priority_queue<int, vector<int>, greater<>> min_heap;

            while (!q.empty()) {
                int node = q.front();
                q.pop();
                ++current_size;
                min_heap.push(a[node]);

                for (int neighbor : adj[node]) {
                    if (!visited[neighbor]) {
                        visited[neighbor] = true;
                        q.push(neighbor);
                    }
                }
            }

            // We need at least current_size - 1 edges to connect this component
            if (current_size > 1) {
                for (int i = 0; i < current_size - 1; ++i) {
                    total_cost += min_heap.top();
                    min_heap.pop();
                }
            }
        }
    }

    // If there is more than one component, we need to connect them
    if (components > 1) {
        priority_queue<int, vector<int>, greater<>> min_heap(a.begin(), a.end());
        for (int i = 0; i < components - 1; ++i) {
            total_cost += min_heap.top();
            min_heap.pop();
        }
    } else if (components == 0) {
        cout << "Impossible" << endl;
        return 0;
    }

    cout << total_cost << endl;
    return 0;
}
