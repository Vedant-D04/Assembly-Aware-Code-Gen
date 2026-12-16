#include <bits/stdc++.h>
using namespace std;

const int MAXN = 2e5 + 5;

int n, q;
vector<int> adj[MAXN];
int cnt[MAXN];
int inTime[MAXN], outTime[MAXN], timer;

void dfs(int node, int parent) {
    inTime[node] = ++timer;
    for (auto child : adj[node]) {
        if (child == parent) continue;
        dfs(child, node);
    }
    outTime[node] = timer;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    cin >> n >> q;
    for (int i = 1; i < n; ++i) {
        int a, b;
        cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }
    for (int i = 0; i < q; ++i) {
        int p, x;
        cin >> p >> x;
        cnt[p] += x;
    }

    dfs(1, -1);

    vector<pair<int, int>> updates;
    for (int i = 1; i <= n; ++i) {
        updates.emplace_back(inTime[i], cnt[i]);
        updates.emplace_back(outTime[i] + 1, -cnt[i]);
    }
    sort(updates.begin(), updates.end());

    int currentSum = 0;
    for (auto &update : updates) {
        currentSum += update.second;
        cnt[update.first] += currentSum;
    }

    for (int i = 1; i <= n; ++i) {
        if (i > 1) cout << " ";
        cout << cnt[i];
    }
    cout << "\n";

    return 0;
}
