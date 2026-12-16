#include <bits/stdc++.h>
using namespace std;

const int MAXN = 2e5 + 5;
vector<int> adj[MAXN];
int enter[MAXN], leave[MAXN], timer = 0;
int cnt[MAXN], ans[MAXN];

void dfs(int node, int parent) {
    enter[node] = ++timer;
    for (auto &child : adj[node]) {
        if (child != parent) {
            dfs(child, node);
        }
    }
    leave[node] = timer;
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

    while (Q--) {
        int p, x;
        cin >> p >> x;
        cnt[enter[p]] += x;
        cnt[leave[p] + 1] -= x;
    }

    for (int i = 1; i <= N; ++i) {
        if (i > 1) {
            cnt[i] += cnt[i - 1];
        }
        ans[enter[i]] += cnt[i];
    }

    for (int i = 1; i <= N; ++i) {
        if (i > 1) {
            ans[i] += ans[i - 1];
        }
        cout << ans[i] << (i == N ? '\n' : ' ');
    }

    return 0;
}
