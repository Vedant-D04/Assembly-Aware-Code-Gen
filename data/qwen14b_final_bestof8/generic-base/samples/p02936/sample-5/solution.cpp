#include <bits/stdc++.h>
using namespace std;

const int MAXN = 2e5 + 5;
vector<int> adj[MAXN];
int in[MAXN], out[MAXN], timer = 0;
int val[MAXN];

void dfs(int node, int parent) {
    in[node] = ++timer;
    for (int child : adj[node]) {
        if (child != parent) {
            dfs(child, node);
        }
    }
    out[node] = timer;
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

    while (Q--) {
        int p, x;
        cin >> p >> x;
        val[in[p]] += x;
        if (out[p] + 1 < N)
            val[out[p] + 1] -= x;
    }

    for (int i = 2; i <= N; ++i) {
        val[i] += val[i - 1];
    }

    for (int i = 1; i <= N; ++i) {
        cout << val[i] << (i == N ? '\n' : ' ');
    }

    return 0;
}
