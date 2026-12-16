#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;
    vector<vector<int>> ki(n);
    int a, b;
    for(int i = 0; i < n-1; ++i) {
        cin >> a >> b;
        a--; b--;
        ki[a].push_back(b);
        ki[b].push_back(a);
    }
    int p, x;
    vector<int> cnt(n, 0);
    vector<pair<int, int>> ops;
    for(int i = 0; i < q; ++i) {
        cin >> p >> x;
        p--;
        ops.emplace_back(p, x);
    }

    vector<int> dist(n, -1);
    queue<int> que;
    dist[0] = 0;
    que.push(0);

    while(!que.empty()) {
        int v = que.front();
        que.pop();
        for(int nv : ki[v]) {
            if(dist[nv] != -1) continue;
            dist[nv] = dist[v] + 1;
            que.push(nv);
        }
    }

    vector<int> order(n);
    iota(order.begin(), order.end(), 0);
    sort(order.begin(), order.end(), [&](int i, int j) { return dist[i] < dist[j]; });

    for(auto [p, x] : ops) {
        for(int nv = p; nv != -1; nv = ki[nv][0]) {
            cnt[nv] += x;
        }
    }

    for(int i = 0; i < n; ++i) {
        cout << cnt[i] << ' ';
    }
    cout << '\n';

    return 0;
}
