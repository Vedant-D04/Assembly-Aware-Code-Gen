#include <bits/stdc++.h>
using namespace std;

vector<int> g[200005];
int in[200005], out[200005], timer;
int cnt[200005];

void dfs(int v, int p = 1) {
    in[v] = ++timer;
    for (auto &to : g[v]) {
        if (to != p) {
            dfs(to, v);
        }
    }
    out[v] = timer;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;

    for (int i = 0; i < n - 1; ++i) {
        int a, b;
        cin >> a >> b;
        g[a].push_back(b);
        g[b].push_back(a);
    }

    dfs(1);

    for (int i = 0; i < q; ++i) {
        int p, x;
        cin >> p >> x;
        ++cnt[in[p]];
        --cnt[out[p] + 1];
    }

    for (int i = 1; i <= n; ++i) {
        cnt[i] += cnt[i - 1];
    }

    for (int i = 1; i <= n; ++i) {
        cout << cnt[in[i]] << (i < n ? ' ' : '\n');
    }

    return 0;
}
