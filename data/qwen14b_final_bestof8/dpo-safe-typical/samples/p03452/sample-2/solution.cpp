#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const ll INF = 1LL << 60;

inline void add_edge(vector<pair<int, ll>> &G, int u, int v, ll w) {
    G[u].emplace_back(v, w);
    G[v].emplace_back(u, -w);
}

bool solve() {
    ll N, M;
    cin >> N >> M;
    vector<pair<int, ll>> G[N];
    int l, r;
    ll d;
    for (int i = 0; i < M; ++i) {
        cin >> l >> r >> d;
        --l; --r;
        add_edge(G, l, r, d);
    }

    vector<ll> pos(N, -INF);
    function<bool(int, int, ll)> dfs = [&](int v, int p, ll x) {
        if (pos[v] != -INF) {
            if (pos[v] != x) return false;
            return true;
        }
        pos[v] = x;
        for (auto &[to, dist] : G[v]) {
            if (to == p) continue;
            if (!dfs(to, v, x + dist)) return false;
        }
        return true;
    };

    for (int i = 0; i < N; ++i) {
        if (pos[i] != -INF) continue;
        if (!dfs(i, -1, 0)) return false;
    }

    return true;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string ans = solve() ? "Yes" : "No";
    cout << ans << "\n";
    return 0;
}
