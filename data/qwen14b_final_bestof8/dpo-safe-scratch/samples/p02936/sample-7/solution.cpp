#include <bits/stdc++.h>
using namespace std;

struct Node {
    int val = 0;
    int lazy = 0;
};

const int MAX_N = 200005;
vector<Node> tree(MAX_N);
vector<vector<int>> adj(MAX_N);

void pushDown(int node, int left, int right) {
    if (tree[node].lazy == 0) return;
    
    int mid = (left + right) / 2;
    tree[2 * node].lazy += tree[node].lazy;
    tree[2 * node + 1].lazy += tree[node].lazy;
    
    tree[2 * node].val += (mid - left + 1) * tree[node].lazy;
    tree[2 * node + 1].val += (right - mid) * tree[node].lazy;
    
    tree[node].lazy = 0;
}

void update(int node, int left, int right, int l, int r, int val) {
    if (l > right || r < left) return;
    if (l <= left && right <= r) {
        tree[node].lazy += val;
        tree[node].val += (right - left + 1) * val;
        return;
    }
    
    pushDown(node, left, right);
    
    int mid = (left + right) / 2;
    update(2 * node, left, mid, l, r, val);
    update(2 * node + 1, mid + 1, right, l, r, val);
    
    tree[node].val = tree[2 * node].val + tree[2 * node + 1].val;
}

int query(int node, int left, int right, int pos) {
    if (left == right) return tree[node].val;
    
    pushDown(node, left, right);
    
    int mid = (left + right) / 2;
    if (pos <= mid) return query(2 * node, left, mid, pos);
    else return query(2 * node + 1, mid + 1, right, pos);
}

int dfs(int u, int parent) {
    static int id = 0;
    int inTime = ++id;
    for (auto v : adj[u]) {
        if (v != parent) dfs(v, u);
    }
    return inTime;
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
        update(1, 1, N, p, p, x);
    }
    
    for (int i = 1; i <= N; ++i) {
        cout << query(1, 1, N, i) << (i == N ? "\n" : " ");
    }
    
    return 0;
}
