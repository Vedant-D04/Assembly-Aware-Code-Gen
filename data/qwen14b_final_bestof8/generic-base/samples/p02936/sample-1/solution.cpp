#include <iostream>
#include <vector>

using namespace std;

const int MAXN = 2e5 + 5;
vector<int> adj[MAXN];
int in[MAXN], out[MAXN], id = 0, dep[MAXN], val[MAXN], ans[MAXN];

void dfs(int u, int d) {
    in[u] = id++;
    dep[u] = d;
    for (auto v : adj[u]) dfs(v, d + 1);
    out[u] = id;
}

struct SegTree {
    int n;
    vector<int> tree;

    SegTree(int _n) : n(_n), tree(4 * n) {}

    void update(int idx, int val) {
        for (tree[idx += n] += val; idx > 1; idx >>= 1)
            tree[idx >> 1] = tree[idx] + tree[idx ^ 1];
    }

    int query(int l, int r) {
        int res = 0;
        for (l += n, r += n; l < r; l >>= 1, r >>= 1) {
            if (l & 1) res += tree[l++];
            if (r & 1) res += tree[--r];
        }
        return res;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, Q;
    cin >> N >> Q;

    for (int i = 0; i < N - 1; ++i) {
        int a, b;
        cin >> a >> b;
        adj[a].push_back(b);
    }

    dfs(1, 0);

    SegTree st(N);

    for (int i = 0; i < Q; ++i) {
        int p, x;
        cin >> p >> x;
        st.update(in[p], x);
        st.update(out[p], -x);
    }

    for (int i = 1; i <= N; ++i) {
        ans[i] = st.query(in[i], in[i] + 1);
    }

    for (int i = 1; i <= N; ++i) {
        cout << ans[i] << (i == N ? '\n' : ' ');
    }

    return 0;
}
