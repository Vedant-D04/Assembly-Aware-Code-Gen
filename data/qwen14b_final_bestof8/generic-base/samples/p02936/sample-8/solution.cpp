#include <bits/stdc++.h>
using namespace std;

struct Node {
    int start, end, l, r;
    Node(int s, int e, int _l, int _r) : start(s), end(e), l(_l), r(_r) {}
};

vector<Node> nodes;
vector<int> values;

void build(int node, int start, int end) {
    if (start == end) {
        nodes[node] = Node(start, end, start, start);
    } else {
        int mid = (start + end) / 2;
        int left = 2 * node;
        int right = 2 * node + 1;
        build(left, start, mid);
        build(right, mid + 1, end);
        nodes[node] = Node(start, end, nodes[left].l, nodes[right].r);
    }
}

void update(int node, int start, int end, int idx, int val) {
    if (start == end) {
        values[start] += val;
    } else {
        int mid = (start + end) / 2;
        if (idx <= mid) {
            update(2 * node, start, mid, idx, val);
        } else {
            update(2 * node + 1, mid + 1, end, idx, val);
        }
        values[nodes[node].l] += values[nodes[2 * node].l];
        values[nodes[node].r] += values[nodes[2 * node + 1].r];
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, Q;
    cin >> N >> Q;

    vector<vector<int>> adj(N + 1);
    for (int i = 0; i < N - 1; ++i) {
        int a, b;
        cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    vector<int> parent(N + 1, 0);
    vector<int> depth(N + 1, 0);
    vector<int> euler(2 * N - 1);
    vector<int> first(N + 1, 0);

    auto dfs = [&](auto&& self, int u, int p, int d) -> void {
        parent[u] = p;
        depth[u] = d;
        first[u] = euler.size();
        euler.push_back(u);
        for (int v : adj[u]) {
            if (v != p) {
                self(self, v, u, d + 1);
                euler.push_back(u);
            }
        }
    };

    dfs(dfs, 1, 0, 0);

    nodes.resize(4 * (2 * N - 1));
    values.assign(2 * N - 1, 0);
    build(1, 0, 2 * N - 2);

    for (int i = 0; i < Q; ++i) {
        int p, x;
        cin >> p >> x;
        int l = first[p];
        int r = euler.size() - 1 - first[p];
        update(1, 0, 2 * N - 2, l, x);
        update(1, 0, 2 * N - 2, r, -x);
    }

    vector<int> result(N);
    for (int i = 1; i <= N; ++i) {
        result[i - 1] = values[first[i]];
    }

    for (int i = 0; i < N; ++i) {
        cout << result[i];
        if (i < N - 1) cout << " ";
    }
    cout << "\n";

    return 0;
}
