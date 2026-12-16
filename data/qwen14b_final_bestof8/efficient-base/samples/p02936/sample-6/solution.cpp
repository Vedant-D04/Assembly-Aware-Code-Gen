#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

struct Node {
    int l, r;
    ll lazy;
};

vector<Node> segtree;
vector<int> arr, depths, starts, ends;
vector<vector<int>> adj;

void build(int node, int start, int end) {
    if (start == end) {
        segtree[node].l = segtree[node].r = start;
        segtree[node].lazy = 0;
    } else {
        int mid = (start + end) / 2;
        build(2 * node, start, mid);
        build(2 * node + 1, mid + 1, end);
        segtree[node].l = start;
        segtree[node].r = end;
        segtree[node].lazy = 0;
    }
}

void push_down(int node) {
    if (segtree[node].lazy != 0) {
        if (segtree[2 * node].l != segtree[2 * node].r) {
            segtree[2 * node].lazy += segtree[node].lazy;
            segtree[2 * node + 1].lazy += segtree[node].lazy;
        }
        arr[segtree[node].l] += segtree[node].lazy;
        arr[segtree[node].r] += segtree[node].lazy;
        segtree[node].lazy = 0;
    }
}

void update_range(int node, int start, int end, int l, int r, int val) {
    if (start > end || start > r || end < l) return;
    if (start >= l && end <= r) {
        segtree[node].lazy += val;
        push_down(node);
        return;
    }
    push_down(node);
    int mid = (start + end) / 2;
    update_range(2 * node, start, mid, l, r, val);
    update_range(2 * node + 1, mid + 1, end, l, r, val);
    arr[segtree[node].l] += segtree[node].lazy;
    arr[segtree[node].r] += segtree[node].lazy;
    segtree[node].lazy = 0;
}

void dfs(int node, int depth, int &timer) {
    starts[node] = timer++;
    depths[node] = depth;
    for (int child : adj[node]) {
        dfs(child, depth + 1, timer);
    }
    ends[node] = timer - 1;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;

    adj.resize(n + 1);
    for (int i = 0; i < n - 1; ++i) {
        int a, b;
        cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    arr.assign(n + 1, 0);
    starts.assign(n + 1, 0);
    ends.assign(n + 1, 0);
    depths.assign(n + 1, 0);

    int timer = 1;
    dfs(1, 0, timer);

    segtree.resize(4 * n);
    build(1, 1, n);

    for (int i = 0; i < q; ++i) {
        int p, x;
        cin >> p >> x;
        update_range(1, 1, n, starts[p], ends[p], x);
    }

    for (int i = 1; i <= n; ++i) {
        cout << arr[i];
        if (i < n) cout << ' ';
        else cout << '\n';
    }

    return 0;
}
