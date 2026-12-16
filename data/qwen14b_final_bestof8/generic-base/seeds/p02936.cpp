#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, q;
    cin >> n >> q;
    vector<vector<int>> ki(n);
    int a, b;
    for(int i = 0; i < n-1; ++i) {
        cin >> a >> b;
        a--, b--;
        ki[a].push_back(b);
        ki[b].push_back(a);
    }
    int p, x, cnt[n+1] = {0};
    for(int i = 0; i < q; ++i) {
        cin >> p >> x;
        cnt[p-1] += x;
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
            cnt[nv] += cnt[v];
            que.push(nv);
        }
    }

    for(int i = 0; i < n; ++i) {
        cout << cnt[i] << ' ';
    }
    
    cout << '\n';

    return 0;
}
