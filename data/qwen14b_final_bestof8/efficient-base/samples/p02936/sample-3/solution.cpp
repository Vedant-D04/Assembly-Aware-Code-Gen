#include <iostream>
#include <vector>
using namespace std;

const int MAXN = 2e5 + 5;
vector<int> adj[MAXN];
int cnt[MAXN], lazy[MAXN];

void update(int node, int start, int end, int l, int r, int val) {
    if (lazy[node] != 0) {
        cnt[node] += lazy[node];
        if (start != end) {
            lazy[2 * node] += lazy[node];
            lazy[2 * node + 1] += lazy[node];
        }
        lazy[node] = 0;
    }
    if (r < start || end < l) return;
    if (l <= start && end <= r) {
        cnt[node] += val;
        if (start != end) {
            lazy[2 * node] += val;
            lazy[2 * node + 1] += val;
        }
        return;
    }
    int mid = (start + end) / 2;
    update(2 * node, start, mid, l, r, val);
    update(2 * node + 1, mid + 1, end, l, r, val);
    cnt[node] = max(cnt[2 * node], cnt[2 * node + 1]);
}

int query(int node, int start, int end, int pos) {
    if (lazy[node] != 0) {
        cnt[node] += lazy[node];
        if (start != end) {
            lazy[2 * node] += lazy[node];
            lazy[2 * node + 1] += lazy[node];
        }
        lazy[node] = 0;
    }
    if (start == end) return cnt[node];
    int mid = (start + end) / 2;
    if (pos <= mid) return query(2 * node, start, mid, pos);
    else return query(2 * node + 1, mid + 1, end, pos);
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

    vector<int> in(N + 1, 0), out(N + 1, 0), timer = {0};
    vector<bool> visited(N + 1, false);

    function<void(int)> dfs = [&](int v) {
        in[v] = timer.back();
        timer.push_back(timer.back() + 1);
        visited[v] = true;
        for (int u : adj[v]) {
            if (!visited[u]) {
                dfs(u);
            }
        }
        out[v] = timer.back();
    };

    dfs(1);

    for (int i = 0; i < Q; ++i) {
        int p, x;
        cin >> p >> x;
        update(1, 0, N - 1, in[p], out[p] - 1, x);
    }

    for (int i = 1; i <= N; ++i) {
        cout << query(1, 0, N - 1, in[i]);
        if (i < N) cout << " ";
    }
    cout << "\n";

    return 0;
}
