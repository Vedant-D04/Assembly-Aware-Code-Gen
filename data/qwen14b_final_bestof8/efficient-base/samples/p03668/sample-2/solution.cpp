#include <bits/stdc++.h>
using namespace std;

vector<vector<int>> adj;
int N;

void dfs(int u, int p, int &maxSize) {
    int size = 1; // Start with the current node
    for (int v : adj[u]) {
        if (v != p && v != 1) { // Avoid parent and vertex 1
            int subtreeSize = 0;
            dfs(v, u, subtreeSize);
            size += subtreeSize;
        }
    }
    maxSize = max(maxSize, size);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> N;
    adj.resize(N + 1);
    for (int i = 0; i < N - 1; ++i) {
        int x, y;
        cin >> x >> y;
        adj[x].push_back(y);
        adj[y].push_back(x);
    }

    int maxSize = 0;
    dfs(1, -1, maxSize);

    if (maxSize % 2 == 0) {
        cout << "Bob\n";
    } else {
        cout << "Alice\n";
    }

    return 0;
}
