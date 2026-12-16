#include <iostream>
#include <vector>

using namespace std;

vector<vector<int>> adj;
vector<int> subtreeSizes;
int n;

void dfs(int u, int p) {
    subtreeSizes[u] = 1;
    for (int v : adj[u]) {
        if (v != p) {
            dfs(v, u);
            subtreeSizes[u] += subtreeSizes[v];
        }
    }
}

int main() {
    cin >> n;
    adj.resize(n + 1);
    subtreeSizes.resize(n + 1, 0);

    for (int i = 0; i < n - 1; ++i) {
        int x, y;
        cin >> x >> y;
        adj[x].push_back(y);
        adj[y].push_back(x);
    }

    dfs(1, -1);

    int totalSubtreeSize = 0;
    for (int i = 1; i <= n; ++i) {
        totalSubtreeSize += subtreeSizes[i];
    }

    int moves = totalSubtreeSize - 1;
    if (moves % 2 == 0) {
        cout << "Bob" << endl;
    } else {
        cout << "Alice" << endl;
    }

    return 0;
}
