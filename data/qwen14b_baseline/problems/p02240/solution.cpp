#include <iostream>
#include <vector>
#include <queue>

using namespace std;

void bfs(vector<vector<int>>& graph, vector<bool>& visited, int start) {
    queue<int> q;
    q.push(start);
    visited[start] = true;

    while (!q.empty()) {
        int u = q.front();
        q.pop();

        for (int v : graph[u]) {
            if (!visited[v]) {
                visited[v] = true;
                q.push(v);
            }
        }
    }
}

int main() {
    int n, m;
    cin >> n >> m;

    vector<vector<int>> graph(n);
    for (int i = 0; i < m; ++i) {
        int s, t;
        cin >> s >> t;
        graph[s].push_back(t);
        graph[t].push_back(s);
    }

    int q;
    cin >> q;

    vector<vector<bool>> reachable(n, vector<bool>(n, false));

    for (int i = 0; i < n; ++i) {
        vector<bool> visited(n, false);
        bfs(graph, visited, i);
        for (int j = 0; j < n; ++j) {
            if (visited[j]) {
                reachable[i][j] = true;
            }
        }
    }

    for (int i = 0; i < q; ++i) {
        int s, t;
        cin >> s >> t;
        if (reachable[s][t]) {
            cout << "yes\n";
        } else {
            cout << "no\n";
        }
    }

    return 0;
}
