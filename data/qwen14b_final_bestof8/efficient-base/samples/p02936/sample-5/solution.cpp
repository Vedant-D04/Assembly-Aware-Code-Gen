#include <bits/stdc++.h>
using namespace std;

const int MAXN = 2e5 + 5;
vector<int> adj[MAXN];
int lazy[4 * MAXN];
int counters[MAXN];
int N, Q;

void build(int node, int start, int end) {
    if (start == end) {
        lazy[node] = 0;
        counters[start] = 0;
    } else {
        int mid = (start + end) / 2;
        build(2 * node, start, mid);
        build(2 * node + 1, mid + 1, end);
        lazy[node] = 0;
        counters[start] = 0;
    }
}

void updateRange(int node, int start, int end, int l, int r, int val) {
    if (lazy[node] != 0) {
        counters[start] += lazy[node];
        if (start != end) {
            lazy[node * 2] += lazy[node];
            lazy[node * 2 + 1] += lazy[node];
        }
        lazy[node] = 0;
    }
    if (start > end || start > r || end < l)
        return;
    if (start >= l && end <= r) {
        counters[start] += val;
        if (start != end) {
            lazy[node * 2] += val;
            lazy[node * 2 + 1] += val;
        }
        return;
    }
    int mid = (start + end) / 2;
    updateRange(node * 2, start, mid, l, r, val);
    updateRange(node * 2 + 1, mid + 1, end, l, r, val);
    counters[start] = max(counters[start], counters[start * 2]);
    counters[start] = max(counters[start], counters[start * 2 + 1]);
}

int query(int node, int start, int end, int idx) {
    if (lazy[node] != 0) {
        counters[start] += lazy[node];
        if (start != end) {
            lazy[node * 2] += lazy[node];
            lazy[node * 2 + 1] += lazy[node];
        }
        lazy[node] = 0;
    }
    if (start == end)
        return counters[start];
    int mid = (start + end) / 2;
    if (idx <= mid)
        return query(node * 2, start, mid, idx);
    else
        return query(node * 2 + 1, mid + 1, end, idx);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> N >> Q;
    for (int i = 0; i < N - 1; ++i) {
        int a, b;
        cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    build(1, 1, N);

    vector<pair<int, int>> ops(Q);
    for (int i = 0; i < Q; ++i) {
        int p, x;
        cin >> p >> x;
        ops[i] = {p, x};
    }

    vector<int> order(N + 1, 0);
    vector<int> enter(N + 1, 0);
    vector<int> exit(N + 1, 0);
    int timer = 0;

    function<void(int, int)> dfs = [&](int u, int parent) -> void {
        enter[u] = ++timer;
        for (auto v : adj[u]) {
            if (v != parent) {
                dfs(v, u);
            }
        }
        exit[u] = ++timer;
    };

    dfs(1, -1);

    for (int i = 0; i < Q; ++i) {
        int p, x;
        tie(p, x) = ops[i];
        updateRange(1, 1, N, enter[p], exit[p], x);
    }

    for (int i = 1; i <= N; ++i) {
        cout << query(1, 1, N, i) << (i == N ? '\n' : ' ');
    }

    return 0;
}
