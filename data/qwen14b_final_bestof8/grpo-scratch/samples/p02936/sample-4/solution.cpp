#include <bits/stdc++.h>
using namespace std;

const int MAXN = 2e5 + 5;
vector<int> adj[MAXN];
int inTime[MAXN], outTime[MAXN], timer = 0;
int arr[MAXN];
int tree[MAXN * 4];

void dfs(int node, int parent) {
    inTime[node] = ++timer;
    for (int child : adj[node]) {
        if (child != parent) {
            dfs(child, node);
        }
    }
    outTime[node] = timer;
}

void build(int node, int start, int end) {
    if (start == end) {
        tree[node] = arr[start];
    } else {
        int mid = (start + end) / 2;
        build(2 * node, start, mid);
        build(2 * node + 1, mid + 1, end);
        tree[node] = tree[2 * node] + tree[2 * node + 1];
    }
}

void updateRange(int node, int start, int end, int l, int r, int val) {
    if (start > end || start > r || end < l)
        return;

    if (start >= l && end <= r) {
        arr[start] += val;
        tree[node] += val;
        return;
    }

    int mid = (start + end) / 2;
    updateRange(2 * node, start, mid, l, r, val);
    updateRange(2 * node + 1, mid + 1, end, l, r, val);
    tree[node] = tree[2 * node] + tree[2 * node + 1];
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, Q;
    cin >> N >> Q;

    for (int i = 0; i < N - 1; ++i) {
        int a, b;
        cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    dfs(1, -1);

    for (int i = 1; i <= N; ++i) {
        arr[inTime[i]] = 0;
    }

    for (int i = 0; i < Q; ++i) {
        int p, x;
        cin >> p >> x;
        updateRange(1, 1, N, inTime[p], outTime[p], x);
    }

    build(1, 1, N);

    for (int i = 1; i <= N; ++i) {
        cout << arr[inTime[i]] << (i == N ? "\n" : " ");
    }

    return 0;
}
