#include <bits/stdc++.h>
using namespace std;

vector<vector<int>> adj;
vector<int> lazy;
vector<int> ans;

void dfs(int node, int parent) {
    if (lazy[node] != 0) {
        ans[node] += lazy[node];
        if (!adj[node].empty()) {
            for (int child : adj[node]) {
                if (child != parent) {
                    lazy[child] += lazy[node];
                }
            }
        }
        lazy[node] = 0;
    }
    for (int child : adj[node]) {
        if (child != parent) {
            dfs(child, node);
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int N, Q;
    cin >> N >> Q;

    adj.resize(N + 1);
    lazy.resize(N + 1, 0);
    ans.resize(N + 1, 0);

    for (int i = 0; i < N - 1; ++i) {
        int a, b;
        cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    for (int i = 0; i < Q; ++i) {
        int p, x;
        cin >> p >> x;
        lazy[p] += x;
    }

    dfs(1, 0);

    for (int i = 1; i <= N; ++i) {
        cout << ans[i] << (i == N ? "\n" : " ");
    }

    return 0;
}
