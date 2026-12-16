#include <bits/stdc++.h>
using namespace std;

typedef vector<int> vi;
typedef vector<vi> vvi;

int BFS(const vvi &G, int source = 0) {
    vi dist(G.size(), -1);
    queue<int> que;
    dist[source] = 0;
    que.push(source);
    int iterations = 0;

    while (!que.empty()) {
        int siz = que.size();
        ++iterations;
        for (int i = 0; i < siz; ++i) {
            int v = que.front(); que.pop();
            for (int to : G[v]) {
                if (dist[to] == -1) {
                    dist[to] = iterations;
                    que.push(to);
                }
            }
        }
    }

    return iterations;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int n, m;
    cin >> n >> m;
    vvi G(n * 2);
    for (int i = 0; i < m; ++i) {
        int a, b;
        cin >> a >> b; a--; b--;
        G[a].emplace_back(b + n);
        G[b].emplace_back(a + n);
        G[a + n].emplace_back(b);
        G[b + n].emplace_back(a);
    }

    int iterations = BFS(G);
    int ans = 0;
    for (int i = 0; i < n; ++i) {
        if (iterations != max(dist[i], dist[i + n])) {
            cout << -1 << '\n';
            return 0;
        }
        ans = max(ans, abs(dist[i] - dist[i + n]));
    }
    cout << ans << '\n';
}
