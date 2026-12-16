#include <bits/stdc++.h>
using namespace std;

const int MAXN = 2e5 + 5;

vector<int> adj[MAXN];
int enter[MAXN], leave[MAXN], timer;
int tree[MAXN * 2];

void dfs(int v, int p = 1) {
    enter[v] = ++timer;
    for (int u : adj[v]) {
        if (u == p) continue;
        dfs(u, v);
    }
    leave[v] = timer;
}

void update(int idx, int val) {
    while (idx < MAXN * 2) {
        tree[idx] += val;
        idx += idx & (-idx);
    }
}

int query(int idx) {
    int sum = 0;
    while (idx > 0) {
        sum += tree[idx];
        idx -= idx & (-idx);
    }
    return sum;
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

    dfs(1);

    for (int i = 0; i < Q; ++i) {
        int p, x;
        cin >> p >> x;
        update(enter[p], x);
        update(leave[p] + 1, -x);
    }

    vector<int> result(N);
    for (int i = 1; i <= N; ++i) {
        result[i - 1] = query(enter[i]);
    }

    for (int i = 0; i < N; ++i) {
        if (i) cout << " ";
        cout << result[i];
    }
    cout << "\n";

    return 0;
}
