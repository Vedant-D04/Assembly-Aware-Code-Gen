#include <iostream>
#include <vector>
using namespace std;

vector<int> adj[200005];
int in[200005], out[200005], timer;
vector<pair<int, int>> updates[200005];
int cnt[200005];

void dfs(int v, int p) {
    in[v] = ++timer;
    for (auto u : adj[v]) {
        if (u == p) continue;
        dfs(u, v);
    }
    out[v] = timer;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int N, Q;
    cin >> N >> Q;

    for (int i = 0; i < N - 1; ++i) {
        int a, b;
        cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    dfs(1, -1);

    for (int i = 0; i < Q; ++i) {
        int p, x;
        cin >> p >> x;
        updates[p].emplace_back(in[p], x);
        updates[p].emplace_back(out[p] + 1, -x);
    }

    for (int i = 1; i <= N; ++i) {
        for (auto [t, x] : updates[i]) {
            cnt[t] += x;
        }
    }

    for (int i = 1; i <= N; ++i) {
        if (i > 1) cout << " ";
        cout << cnt[in[i]];
    }
    cout << "\n";

    return 0;
}
