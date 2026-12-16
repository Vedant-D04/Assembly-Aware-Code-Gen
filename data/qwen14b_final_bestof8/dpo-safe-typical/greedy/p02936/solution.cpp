#include <bits/stdc++.h>
using namespace std;

const int MAXN = 2e5 + 5;

int n, q;
int ki[MAXN][2], deg[MAXN];
int cnt[MAXN], dist[MAXN];
queue<int> que;

void add_edge(int u, int v) {
    ki[u][deg[u]++] = v;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n >> q;
    for(int i = 0; i < n-1; ++i) {
        int a, b;
        cin >> a >> b;
        add_edge(a-1, b-1);
        add_edge(b-1, a-1);
    }

    int p, x;
    for(int i = 0; i < q; ++i) {
        cin >> p >> x;
        cnt[p-1] += x;
    }

    memset(dist, -1, sizeof(dist));
    dist[0] = 0;
    que.push(0);

    while(!que.empty()) {
        int v = que.front();
        que.pop();
        for(int i = 0; i < deg[v]; ++i) {
            int nv = ki[v][i];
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
