#include <bits/stdc++.h>
using namespace std;

const int MAXN = 2e5 + 5;
vector<int> adj[MAXN];
int inTime[MAXN], outTime[MAXN], timer = 0, counters[MAXN];
vector<pair<int, int>> updates[MAXN];

void dfs(int node, int parent) {
    inTime[node] = ++timer;
    for (auto &[child, value] : updates[node]) {
        counters[child] += value;
    }
    for (int child : adj[node]) {
        if (child != parent) {
            dfs(child, node);
        }
    }
    outTime[node] = ++timer;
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

    for (int i = 0; i < Q; ++i) {
        int p, x;
        cin >> p >> x;
        updates[p].emplace_back(p, x);
    }

    dfs(1, -1);

    for (int i = 1; i <= N; ++i) {
        cout << counters[i] << (i == N ? '\n' : ' ');
    }

    return 0;
}
