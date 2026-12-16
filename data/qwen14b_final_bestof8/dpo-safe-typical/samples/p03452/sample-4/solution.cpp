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
    vector<vector<Edge>> G(N);
    int l, r;
    ll d;
    for (int i = 0; i < M; ++i) {
        cin >> l >> r >> d;
        --l; --r;
        G[l].push_back(Edge{r, d});
        G[r].push_back(Edge{l, -d});
    }

    vector<ll> pos(N, 0);
    vector<bool> visited(N, false);

    function<bool(int, int, ll)> dfs = [&](int v, int p, ll x) {
        if (visited[v]) {
            return pos[v] == x;
        }
        visited[v] = true;
        pos[v] = x;
        for (auto& e : G[v]) {
            if (e.to == p) continue;
            if (!dfs(e.to, v, x + e.dist)) return false;
        }
        return true;
    };

    for (int i = 0; i < N; ++i) {
        if (!visited[i] && !dfs(i, -1, 0)) return false;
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
