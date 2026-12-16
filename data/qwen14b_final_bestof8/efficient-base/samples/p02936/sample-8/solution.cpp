#include <bits/stdc++.h>
using namespace std;

#define ll long long

const int MAXN = 2e5 + 5;

vector<int> adj[MAXN];
int depth[MAXN], euler[MAXN], first_index[MAXN], timer = 0;
ll segtree[4 * MAXN];

void dfs(int node, int parent, int d) {
    depth[node] = d;
    first_index[node] = timer;
    euler[timer++] = node;
    for (int child : adj[node]) {
        if (child != parent) {
            dfs(child, node, d + 1);
            euler[timer++] = node;
        }
    }
}

void build(int node, int start, int end) {
    if (start == end)
        segtree[node] = 0;
    else {
        int mid = (start + end) / 2;
        build(2 * node, start, mid);
        build(2 * node + 1, mid + 1, end);
        segtree[node] = segtree[2 * node] + segtree[2 * node + 1];
    }
}

void update(int node, int start, int end, int l, int r, ll val) {
    if (r < start || end < l)
        return;
    if (l <= start && end <= r) {
        segtree[node] += val;
        return;
    }
    int mid = (start + end) / 2;
    update(2 * node, start, mid, l, r, val);
    update(2 * node + 1, mid + 1, end, l, r, val);
    segtree[node] = segtree[2 * node] + segtree[2 * node + 1];
}

ll query(int node, int start, int end, int pos) {
    if (start == end)
        return segtree[node];
    int mid = (start + end) / 2;
    if (pos <= mid)
        return query(2 * node, start, mid, pos);
    else
        return query(2 * node + 1, mid + 1, end, pos);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, Q;
    cin >> N >> Q;

    for (int i = 0; i < N - 1; ++i) {
        int a, b;
        cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    dfs(1, -1, 0);

    build(1, 0, N - 1);

    for (int i = 0; i < Q; ++i) {
        int p, x;
        cin >> p >> x;
        update(1, 0, N - 1, first_index[p], timer - 1, x);
    }

    vector<ll> result(N);
    for (int i = 0; i < N; ++i) {
        result[euler[i]] = query(1, 0, N - 1, i);
    }

    for (int i = 0; i < N; ++i) {
        cout << result[i] << (i < N - 1 ? ' ' : '\n');
    }

    return 0;
}
