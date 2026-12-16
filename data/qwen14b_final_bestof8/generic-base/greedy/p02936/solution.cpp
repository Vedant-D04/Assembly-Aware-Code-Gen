#include <bits/stdc++.h>
using namespace std;

struct Node {
    int start, end;
    int lazy = 0;
};

vector<Node> tree;
vector<int> arr;
vector<vector<int>> adj;

void build(int node, int start, int end) {
    tree[node].start = start;
    tree[node].end = end;
    if (start == end) {
        tree[node].lazy = 0;
    } else {
        int mid = (start + end) / 2;
        build(2 * node, start, mid);
        build(2 * node + 1, mid + 1, end);
        tree[node].lazy = 0;
    }
}

void update_range(int node, int start, int end, int l, int r, int val) {
    if (tree[node].lazy != 0) {
        arr[tree[node].start] += tree[node].lazy;
        if (tree[node].start != tree[node].end) {
            tree[2 * node].lazy += tree[node].lazy;
            tree[2 * node + 1].lazy += tree[node].lazy;
        }
        tree[node].lazy = 0;
    }
    if (start > end || start > r || end < l)
        return;
    if (start >= l && end <= r) {
        arr[start] += val;
        if (start != end) {
            tree[2 * node].lazy += val;
            tree[2 * node + 1].lazy += val;
        }
        return;
    }
    int mid = (start + end) / 2;
    update_range(2 * node, start, mid, l, r, val);
    update_range(2 * node + 1, mid + 1, end, l, r, val);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, Q;
    cin >> N >> Q;

    adj.resize(N + 1);
    for (int i = 0; i < N - 1; ++i) {
        int a, b;
        cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    vector<int> depth(N + 1, 0);
    vector<int> euler;
    vector<int> first_occurrence(N + 1, -1);

    function<void(int, int)> dfs = [&](int u, int d) {
        depth[u] = d;
        first_occurrence[u] = euler.size();
        euler.push_back(u);
        for (int v : adj[u]) {
            if (first_occurrence[v] == -1) {
                dfs(v, d + 1);
                euler.push_back(u);
            }
        }
    };

    dfs(1, 0);

    int n = euler.size();
    tree.resize(4 * n);
    arr.resize(n, 0);
    build(1, 0, n - 1);

    while (Q--) {
        int p, x;
        cin >> p >> x;
        int l = first_occurrence[p];
        int r = euler.size() - 1 - first_occurrence[p];
        update_range(1, 0, n - 1, l, r, x);
    }

    for (int i = 1; i <= N; ++i) {
        cout << arr[first_occurrence[i]] << (i == N ? "\n" : " ");
    }

    return 0;
}
