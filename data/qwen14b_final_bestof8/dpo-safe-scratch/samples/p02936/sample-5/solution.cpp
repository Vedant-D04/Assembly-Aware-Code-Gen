#include <bits/stdc++.h>
using namespace std;

const int MAXN = 2e5 + 5;
const int MAXQ = 2e5 + 5;

vector<int> adj[MAXN];
int entry_time[MAXN], exit_time[MAXN], euler_tour[MAXN], timer;
int seg_tree[4 * MAXN];

void euler_tour_dfs(int node, int parent) {
    entry_time[node] = timer;
    euler_tour[timer++] = node;
    for (int child : adj[node]) {
        if (child != parent) {
            euler_tour_dfs(child, node);
        }
    }
    exit_time[node] = timer - 1;
}

void build_segment_tree(int node, int start, int end) {
    if (start == end) {
        seg_tree[node] = 0;
    } else {
        int mid = (start + end) / 2;
        build_segment_tree(2 * node, start, mid);
        build_segment_tree(2 * node + 1, mid + 1, end);
        seg_tree[node] = seg_tree[2 * node] + seg_tree[2 * node + 1];
    }
}

void update_segment_tree(int node, int start, int end, int l, int r, int val) {
    if (l > r) return;
    if (start == l && end == r) {
        seg_tree[node] += val;
        return;
    }
    int mid = (start + end) / 2;
    update_segment_tree(2 * node, start, mid, l, min(r, mid), val);
    update_segment_tree(2 * node + 1, mid + 1, end, max(l, mid + 1), r, val);
    seg_tree[node] = seg_tree[2 * node] + seg_tree[2 * node + 1];
}

int query_segment_tree(int node, int start, int end, int pos) {
    if (start == end) {
        return seg_tree[node];
    }
    int mid = (start + end) / 2;
    if (pos <= mid) {
        return query_segment_tree(2 * node, start, mid, pos);
    } else {
        return query_segment_tree(2 * node + 1, mid + 1, end, pos);
    }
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

    timer = 0;
    euler_tour_dfs(1, -1);

    build_segment_tree(1, 0, N - 1);

    for (int j = 0; j < Q; ++j) {
        int p, x;
        cin >> p >> x;
        update_segment_tree(1, 0, N - 1, entry_time[p], exit_time[p], x);
    }

    vector<int> result(N);
    for (int i = 0; i < N; ++i) {
        result[euler_tour[i] - 1] = query_segment_tree(1, 0, N - 1, i);
    }

    for (int i = 0; i < N; ++i) {
        if (i > 0) cout << " ";
        cout << result[i];
    }
    cout << "\n";

    return 0;
}
