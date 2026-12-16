#include <iostream>
#include <queue>
using namespace std;

const int MAXN = 200005;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;

    vector<int> adj[MAXN];
    int a, b;
    for(int i = 0; i < n - 1; ++i) {
        cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    int cnt[MAXN] = {0}, inc[MAXN] = {0};
    for(int i = 0; i < q; ++i) {
        cin >> a >> b;
        inc[a] += b;
    }

    int dist[MAXN] = {-1};
    queue<int> que;
    dist[1] = 0;
    que.push(1);

    while(!que.empty()) {
        int v = que.front();
        que.pop();
        for(int nv : adj[v]) {
            if(dist[nv] != -1) continue;
            dist[nv] = dist[v] + 1;
            cnt[nv] += cnt[v] + inc[v];
            que.push(nv);
        }
    }

    for(int i = 1; i <= n; ++i) {
        cout << cnt[i] + inc[i] << ' ';
    }
    cout << '\n';

    return 0;
}
