#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

const int MAXN = 200010;
vector<int> adj[MAXN];
int subtree_size[MAXN];
int parent[MAXN];
int depth[MAXN];
int heavy_child[MAXN];
int pos_in_euler[MAXN];
int euler_path[MAXN];
int chain_head[MAXN];
int chain_pos[MAXN];
int chain_id[MAXN];
int segtree[MAXN * 4];

void dfs(int node, int par, int dep) {
    depth[node] = dep;
    parent[node] = par;
    subtree_size[node] = 1;
    heavy_child[node] = -1;
    int max_child_size = 0;

    for (int child : adj[node]) {
        if (child != par) {
            dfs(child, node, dep + 1);
            subtree_size[node] += subtree_size[child];
            if (subtree_size[child] > max_child_size) {
                max_child_size = subtree_size[child];
                heavy_child[node] = child;
            }
        }
    }
}

void hld(int node, int par, int &chain_no, int &pos) {
    chain_id[node] = chain_no;
    chain_pos[node] = pos;
    pos_in_euler[pos++] = node;
    euler_path[pos - 1] = node;

    if (heavy_child[node] != -1) {
        hld(heavy_child[node], node, chain_no, pos);
    }

    for (int child : adj[node]) {
        if (child != par && child != heavy_child[node]) {
            ++chain_no;
            hld(child, node, chain_no, pos);
        }
    }
}

void build_segtree(int node, int start, int end) {
    if (start == end) {
        segtree[node] = 0;
    } else {
        int mid = (start + end) / 2;
        build_segtree(node << 1, start, mid);
        build_segtree(node << 1 | 1, mid + 1, end);
        segtree[node] = 0;
    }
}

void update_segtree(int node, int start, int end, int idx, int val) {
    if (start == end) {
        segtree[node] += val;
    } else {
        int mid = (start + end) / 2;
        if (idx <= mid) {
            update_segtree(node << 1, start, mid, idx, val);
        } else {
            update_segtree(node << 1 | 1, mid + 1, end, idx, val);
        }
        segtree[node] = segtree[node << 1] + segtree[node << 1 | 1];
    }
}

int query_segtree(int node, int start, int end, int l, int r) {
    if (r < start || end < l) {
        return 0;
    }
    if (l <= start && end <= r) {
        return segtree[node];
    }
    int mid = (start + end) / 2;
    int left_sum = query_segtree(node << 1, start, mid, l, r);
    int right_sum = query_segtree(node << 1 | 1, mid + 1, end, l, r);
    return left_sum + right_sum;
}

int query_up(int u, int v) {
    int res = 0;
    while (chain_id[u] != chain_id[v]) {
        int top = chain_head[chain_id[u]];
        res += query_segtree(1, 0, MAXN - 1, pos_in_euler[top], pos_in_euler[u]);
        u = parent[top];
    }
    res += query_segtree(1, 0, MAXN - 1, pos_in_euler[v], pos_in_euler[u]);
    return res;
}

void update_all(int u, int val) {
    update_segtree(1, 0, MAXN - 1, pos_in_euler[u], val);
    if (heavy_child[u] != -1) {
        update_all(heavy_child[u], val);
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, Q;
    cin >> N >> Q;

    for (int i = 1; i < N; ++i) {
        int a, b;
        cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    dfs(1, -1, 0);
    int chain_no = 0, pos = 0;
    hld(1, -1, chain_no, pos);

    for (int i = 1; i <= N; ++i) {
        if (heavy_child[i] == -1) {
            chain_head[chain_id[i]] = i;
        }
    }

    build_segtree(1, 0, MAXN - 1);

    while (Q--) {
        int p, x;
        cin >> p >> x;
        update_all(p, x);
    }

    for (int i = 1; i <= N; ++i) {
        if (i != 1) {
            cout << " ";
        }
        cout << query_up(i, 1);
    }
    cout << "\n";

    return 0;
}
