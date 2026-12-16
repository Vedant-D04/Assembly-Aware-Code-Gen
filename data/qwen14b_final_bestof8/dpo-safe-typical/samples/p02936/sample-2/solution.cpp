#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;

    // Adjacency list
    int ki[n];
    memset(ki, 0, n * sizeof(int));
    int adj[n][n];
    memset(adj, 0, n * n * sizeof(int));
    int deg[n];
    memset(deg, 0, n * sizeof(int));

    int a, b;
    for(int i = 0; i < n-1; ++i) {
        cin >> a >> b;
        a--; b--;
        adj[a][deg[a]++] = b;
        adj[b][deg[b]++] = a;
    }

    // Operations
    int op[q][2];
    for(int i = 0; i < q; ++i) {
        cin >> op[i][0] >> op[i][1];
        op[i][0]--;
    }

    // Counters
    int cnt[n];
    memset(cnt, 0, n * sizeof(int));

    // Process operations
    for(int i = 0; i < q; ++i) {
        int p = op[i][0];
        int x = op[i][1];
        cnt[p] += x;
    }

    // BFS to propagate counts
    bool visited[n];
    memset(visited, false, n * sizeof(bool));
    queue<int> que;
    que.push(0);
    visited[0] = true;

    while(!que.empty()) {
        int v = que.front();
        que.pop();
        for(int i = 0; i < deg[v]; ++i) {
            int nv = adj[v][i];
            if(!visited[nv]) {
                visited[nv] = true;
                cnt[nv] += cnt[v];
                que.push(nv);
            }
        }
    }

    // Output results
    for(int i = 0; i < n; ++i) {
        cout << cnt[i] << ' ';
    }
    cout << '\n';

    return 0;
}
