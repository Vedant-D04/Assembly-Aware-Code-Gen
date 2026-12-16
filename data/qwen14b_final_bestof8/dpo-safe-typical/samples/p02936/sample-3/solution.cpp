#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;

    int ki[n][2], cnt[n+1] = {0};

    for(int i = 0; i < n-1; ++i) {
        cin >> ki[i][0] >> ki[i][1];
        ki[i][0]--;
        ki[i][1]--;
    }

    int p, x;
    for(int i = 0; i < q; ++i) {
        cin >> p >> x;
        cnt[p-1] += x;
    }

    int dist[n];
    fill(dist, dist+n, -1);
    queue<int> que;
    dist[0] = 0;
    que.push(0);

    while(!que.empty()) {
        int v = que.front();
        que.pop();
        for(int i = 0; i < n-1; ++i) {
            int a = ki[i][0], b = ki[i][1];
            int nv = (a == v) ? b : a;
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
