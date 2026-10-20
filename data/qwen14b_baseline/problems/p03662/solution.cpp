#include <bits/stdc++.h>
using namespace std;

vector<vector<int>> adj;
vector<bool> visited;
int fennec_reach, snuke_reach;

void dfs(int node, int parent, int &reach) {
    visited[node] = true;
    reach++;
    for (int neighbor : adj[node]) {
        if (!visited[neighbor] && neighbor != parent) {
            dfs(neighbor, node, reach);
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;
    adj.resize(N + 1);
    visited.resize(N + 1, false);

    for (int i = 0; i < N - 1; ++i) {
        int a, b;
        cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    // Calculate the number of nodes reachable from cell 1 (Fennec's starting point)
    fennec_reach = 0;
    dfs(1, -1, fennec_reach);

    // Calculate the number of nodes reachable from cell N (Snuke's starting point)
    visited.assign(N + 1, false);
    snuke_reach = 0;
    dfs(N, -1, snuke_reach);

    // Total nodes excluding the starting points
    int total_nodes = N - 2;

    // If Fennec can reach more or equal nodes than Snuke, Fennec wins
    if (fennec_reach >= snuke_reach) {
        cout << "Fennec\n";
    } else {
        cout << "Snuke\n";
    }

    return 0;
}
