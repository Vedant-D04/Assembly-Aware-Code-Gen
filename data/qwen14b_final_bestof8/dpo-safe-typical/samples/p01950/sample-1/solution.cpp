#include <bits/stdc++.h>
using namespace std;

const int MAX_N = 100000;
const int MAX_M = 100000;

int n, m;
vector<pair<int, int>> adj[MAX_N];
bool visited[MAX_N];

int bfs() {
    queue<int> q;
    q.push(0);
    visited[0] = true;
    int d = 0;
    int size = 1;
    while (!q.empty()) {
        int new_size = 0;
        while (size--) {
            int u = q.front();
            q.pop();
            for (auto& [v, _] : adj[u]) {
                if (!visited[v]) {
                    visited[v] = true;
                    q.push(v);
                    new_size++;
                }
            }
        }
        if (new_size == 0) break;
        size = new_size;
        d++;
    }
    return d;
}

int main() {
    cin >> n >> m;
    for (int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v;
        u--; v--;
        adj[u].emplace_back(v, 0);
        adj[v].emplace_back(u, 0);
    }
    int result = bfs();
    if (result >= n) {
        cout << -1 << '\n';
    } else {
        cout << result << '\n';
    }
    return 0;
}
