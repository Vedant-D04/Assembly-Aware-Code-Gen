#include <iostream>
#include <vector>
#include <queue>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;

    // Preallocate space for adjacency list
    vector<vector<int>> adj(n);
    int a, b;
    for(int i = 0; i < n - 1; ++i) {
        cin >> a >> b;
        a--; b--;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    // Preallocate space for increments
    vector<int> inc(n, 0);
    for(int i = 0; i < q; ++i) {
        cin >> a >> b;
        inc[a-1] += b;
    }

    vector<int> dist(n, -1);
    queue<int> que;
    dist[0] = 0;
    que.push(0);

    while(!que.empty()) {
        int v = que.front();
        que.pop();
        for(int nv : adj[v]) {
            if(dist[nv] != -1) continue;
            dist[nv] = dist[v] + 1;
            inc[nv] += inc[v];
            que.push(nv);
        }
    }

    for(int i = 0; i < n; ++i) {
        cout << inc[i] << ' ';
    }
    cout << '\n';

    return 0;
}
