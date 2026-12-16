#include <bits/stdc++.h>
using namespace std;

const int MAX_N = 200005;

int n, q;
int a[MAX_N], b[MAX_N];
vector<int> adj[MAX_N];
int cnt[MAX_N];
int dist[MAX_N];
queue<int> que;

void bfs() {
    dist[0] = 0;
    que.push(0);
    while (!que.empty()) {
        int v = que.front(); que.pop();
        for (int nv : adj[v]) {
            if (dist[nv] == -1) {
                dist[nv] = dist[v] + 1;
                cnt[nv] += cnt[v];
                que.push(nv);
            }
        }
    }
}

int main() {
    cin >> n >> q;
    for (int i = 0; i < n - 1; ++i) {
        cin >> a[i] >> b[i];
        a[i]--; b[i]--;
        adj[a[i]].push_back(b[i]);
        adj[b[i]].push_back(a[i]);
    }
    fill(cnt, cnt + n, 0);
    for (int i = 0; i < q; ++i) {
        cin >> a[i] >> b[i];
        a[i]--;
        cnt[a[i]] += b[i];
    }
    fill(dist, dist + n, -1);
    bfs();
    for (int i = 0; i < n; ++i) {
        cout << cnt[i] << (i == n - 1 ? '\n' : ' ');
    }
    return 0;
}
