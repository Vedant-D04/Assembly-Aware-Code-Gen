#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int N;
    cin >> N;

    vector<vector<int>> adj(N + 1);
    for (int i = 0; i < N - 1; ++i) {
        int x, y;
        cin >> x >> y;
        adj[x].push_back(y);
        adj[y].push_back(x);
    }

    // Function to calculate the size of the subtree rooted at node u
    function<int(int, int)> dfs = [&](int u, int p) -> int {
        int size = 1;
        for (int v : adj[u]) {
            if (v != p) {
                size += dfs(v, u);
            }
        }
        return size;
    };

    // Calculate the size of the subtree rooted at vertex 1
    int subtree_size = dfs(1, -1);

    // If the size of the subtree rooted at vertex 1 is odd, Alice wins
    // Otherwise, Bob wins
    if (subtree_size % 2 == 1) {
        cout << "Alice\n";
    } else {
        cout << "Bob\n";
    }

    return 0;
}
