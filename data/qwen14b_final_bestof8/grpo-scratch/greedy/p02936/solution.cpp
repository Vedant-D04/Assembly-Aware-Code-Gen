#include <bits/stdc++.h>
using namespace std;

const int MAXN = 2e5 + 5;
vector<int> adj[MAXN];
int cnt[MAXN], lazy[MAXN];

void dfs(int u, int p) {
    for (int v : adj[u]) {
        if (v == p) continue;
        dfs(v, u);
        cnt[u] += cnt[v];
    }
}

void update(int u, int p, int l, int r, int val) {
    if (l > r) return;
    if (l == r) {
        cnt[u] += val;
        return;
    }
    int mid = (l + r) / 2;
    if (lazy[u] != 0) {
        cnt[2 * u] += lazy[u];
        cnt[2 * u + 1] += lazy[u];
        lazy[2 * u] += lazy[u];
        lazy[2 * u + 1] += lazy[u];
        lazy[u] = 0;
    }
    if (l <= mid) update(2 * u, u, l, mid, val);
    if (mid + 1 <= r) update(2 * u + 1, u, mid + 1, r, val);
    cnt[u] = cnt[2 * u] + cnt[2 * u + 1];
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

    for (int i = 0; i < Q; ++i) {
        int p, x;
        cin >> p >> x;
        update(1, 0, 1, N, x);
    }

    dfs(1, 0);

    for (int i = 1; i <= N; ++i) {
        cout << cnt[i] << (i == N ? "\n" : " ");
    }

    return 0;
}
