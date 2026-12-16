#include <bits/stdc++.h>
using namespace std;

vector<int> adj[100001];
int grundy[100001];

int dfs(int u, int p) {
    if (grundy[u] != -1) return grundy[u];
    vector<int> child_grundy;
    for (int v : adj[u]) {
        if (v == p) continue;
        child_grundy.push_back(dfs(v, u));
    }
    sort(child_grundy.begin(), child_grundy.end());
    int mex = 0;
    for (int g : child_grundy) {
        if (g == mex) ++mex;
    }
    return grundy[u] = mex;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int N;
    cin >> N;
    for (int i = 0; i < N - 1; ++i) {
        int x, y;
        cin >> x >> y;
        adj[x].push_back(y);
        adj[y].push_back(x);
    }

    memset(grundy, -1, sizeof(grundy));
    dfs(1, -1);

    if (grundy[1] > 0) cout << "Alice\n";
    else cout << "Bob\n";

    return 0;
}
