#include <iostream>
#include <vector>
#include <queue>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;

    vector<vector<int>> adj(n);
    for(int i = 0; i < n - 1; ++i) {
        int a, b;
        cin >> a >> b;
        a--; b--;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    vector<int> updates(n, 0);
    for(int i = 0; i < q; ++i) {
        int p, x;
        cin >> p >> x;
        p--;
        updates[p] += x;
    }

    vector<int> cnt(n, 0);
    queue<int> que;
    que.push(0);

    while(!que.empty()) {
        int v = que.front();
        que.pop();
        for(int nv : adj[v]) {
            cnt[nv] += cnt[v] + updates[v];
            que.push(nv);
        }
    }

    for(int i = 0; i < n; ++i) {
        cout << cnt[i] << ' ';
    }
    
    cout << '\n';

    return 0;
}
