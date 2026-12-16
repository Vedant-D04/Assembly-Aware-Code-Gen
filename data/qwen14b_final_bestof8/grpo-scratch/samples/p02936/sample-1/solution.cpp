#include <bits/stdc++.h>
using namespace std;

const int MAXN = 2e5 + 5;
const int MAXQ = 2e5 + 5;

vector<int> adj[MAXN];
int euler_tour[MAXN], first_occurrence[MAXN];
int depth[MAXN];
int segtree[4 * MAXN], lazy[4 * MAXN];
int n, q;

void dfs(int node, int parent, int d) {
    static int time = 0;
    first_occurrence[node] = time;
    euler_tour[time++] = node;
    depth[node] = d;
    for (int child : adj[node]) {
        if (child != parent) {
            dfs(child, node, d + 1);
            euler_tour[time++] = node;
        }
    }
}

void build_segtree(int node, int start, int end) {
    if (start == end) {
        segtree[node] = 0;
        lazy[node] = 0;
    } else {
        int mid = (start + end) / 2;
        build_segtree(2 * node, start, mid);
        build_segtree(2 * node + 1, mid + 1, end);
        segtree[node] = 0;
        lazy[node] = 0;
    }
}

void push_down(int node, int start, int end) {
    if (lazy[node] != 0) {
        int mid = (start + end) / 2;
        segtree[2 * node] += lazy[node];
        lazy[2 * node] += lazy[node];
        segtree[2 * node + 1] += lazy[node];
        lazy[2 * node + 1] += lazy[node];
        lazy[node] = 0;
    }
}

void update_range(int node, int start, int end, int l, int r, int val) {
    if (l > end || r < start) return;
    if (l <= start && end <= r) {
        segtree[node] += val;
        lazy[node] += val;
        return;
    }
    push_down(node, start, end);
    int mid = (start + end) / 2;
    update_range(2 * node, start, mid, l, r, val);
    update_range(2 * node + 1, mid + 1, end, l, r, val);
    segtree[node] = segtree[2 * node] + segtree[2 * node + 1];
}

int query_range(int node, int start, int end, int l, int r) {
    if (l > end || r < start) return 0;
    if (l <= start && end <= r) return segtree[node];
    push_down(node, start, end);
    int mid = (start + end) / 2;
    int left_sum = query_range(2 * node, start, mid, l, r);
    int right_sum = query_range(2 * node + 1, mid + 1, end, l, r);
    return left_sum + right_sum;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    cin >> n >> q;
    for (int i = 0; i < n - 1; ++i) {
        int a, b;
        cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    dfs(1, -1, 0);

    build_segtree(1, 0, n - 1);

    for (int i = 0; i < q; ++i) {
        int p, x;
        cin >> p >> x;
        int l = first_occurrence[p];
        int r = first_occurrence[p] + depth[p];
        update_range(1, 0, n - 1, l, r, x);
    }

    vector<int> result(n);
    for (int i = 0; i < n; ++i) {
        result[euler_tour[i]] = query_range(1, 0, n - 1, i, i);
    }

    for (int i = 0; i < n; ++i) {
        if (i > 0) cout << " ";
        cout << result[i + 1];
    }
    cout << "\n";

    return 0;
}
