#include <bits/stdc++.h>
using namespace std;

struct Node {
    int start, end;
    int val = 0;
    int lazy = 0;
};

vector<Node> tree;
vector<int> arr;
vector<int> euler;
vector<int> depth;
vector<int> first;
vector<int> second;
vector<int> parent;

void build(int node, int start, int end) {
    tree[node].start = start;
    tree[node].end = end;
    if (start == end) {
        tree[node].val = arr[start];
    } else {
        int mid = (start + end) / 2;
        build(2 * node, start, mid);
        build(2 * node + 1, mid + 1, end);
        tree[node].val = tree[2 * node].val + tree[2 * node + 1].val;
    }
}

void update(int node, int start, int end, int l, int r, int val) {
    if (tree[node].lazy != 0) {
        tree[node].val += (end - start + 1) * tree[node].lazy;
        if (start != end) {
            tree[2 * node].lazy += tree[node].lazy;
            tree[2 * node + 1].lazy += tree[node].lazy;
        }
        tree[node].lazy = 0;
    }
    if (start > end || start > r || end < l) return;
    if (start >= l && end <= r) {
        tree[node].val += (end - start + 1) * val;
        if (start != end) {
            tree[2 * node].lazy += val;
            tree[2 * node + 1].lazy += val;
        }
        return;
    }
    int mid = (start + end) / 2;
    update(2 * node, start, mid, l, r, val);
    update(2 * node + 1, mid + 1, end, l, r, val);
    tree[node].val = tree[2 * node].val + tree[2 * node + 1].val;
}

int query(int node, int start, int end, int l, int r) {
    if (start > end || start > r || end < l) return 0;
    if (tree[node].lazy != 0) {
        tree[node].val += (end - start + 1) * tree[node].lazy;
        if (start != end) {
            tree[2 * node].lazy += tree[node].lazy;
            tree[2 * node + 1].lazy += tree[node].lazy;
        }
        tree[node].lazy = 0;
    }
    if (start >= l && end <= r) return tree[node].val;
    int mid = (start + end) / 2;
    int p1 = query(2 * node, start, mid, l, r);
    int p2 = query(2 * node + 1, mid + 1, end, l, r);
    return (p1 + p2);
}

void dfs(int u, int d, int& timer) {
    euler[timer] = u;
    depth[timer] = d;
    first[u] = timer++;
    for (auto v : adj[u]) {
        if (v != parent[u]) {
            parent[v] = u;
            dfs(v, d + 1, timer);
            euler[timer] = u;
            depth[timer] = d;
            second[u] = timer++;
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int N, Q;
    cin >> N >> Q;
    adj.resize(N + 1);
    arr.resize(2 * N - 1);
    euler.resize(2 * N - 1);
    depth.resize(2 * N - 1);
    first.resize(N + 1);
    second.resize(N + 1);
    parent.resize(N + 1);
    tree.resize(4 * (2 * N - 1));

    for (int i = 0; i < N - 1; ++i) {
        int a, b;
        cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    int timer = 0;
    dfs(1, 0, timer);

    for (int i = 0; i < 2 * N - 1; ++i) {
        arr[i] = 0;
    }

    build(1, 0, 2 * N - 2);

    while (Q--) {
        int p, x;
        cin >> p >> x;
        int l = first[p];
        int r = second[p];
        update(1, 0, 2 * N - 2, l, r, x);
    }

    for (int i = 0; i < N; ++i) {
        if (i > 0) cout << " ";
        cout << query(1, 0, 2 * N - 2, first[i + 1], first[i + 1]);
    }
    cout << "\n";

    return 0;
}
