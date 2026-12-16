#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const ll INF = 1LL << 60;

struct Edge {
    int to;
    ll dist;
};

bool solve() {
    ll N, M;
    cin >> N >> M;
    vector<vector<pair<int, ll>>> G(N);
    int l, r;
    ll d;
    for (int i = 0; i < M; ++i) {
        cin >> l >> r >> d;
        --l; --r;
        G[l].emplace_back(r, d);
        G[r].emplace_back(l, -d);
    }

    vector<ll> pos(N, -INF);
    vector<int> visited(N, 0);

    function<bool(int, int, ll)> dfs = [&](int v, int p, ll x) {
        if (pos[v] != -INF) {
            return pos[v] == x;
        }
        pos[v] = x;
        visited[v] = 1;
        for (auto& [to, dist] : G[v]) {
            if (to == p || visited[to] && !dfs(to, v, x + dist)) {
                return false;
            }
        }
        return true;
    };

    for (int i = 0; i < N; ++i) {
        if (!visited[i] && !dfs(i, -1, 0)) {
            return false;
        }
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
