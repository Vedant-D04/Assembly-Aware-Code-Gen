#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const ll INF = 1LL << 60;

bool solve() {
    ll N, M;
    cin >> N >> M;
    vector<vector<pair<int, ll>>> G(N);

    int l, r;
    ll d;
    for (int i = 0; i < M; ++i) {
        cin >> l >> r >> d;
        G[l - 1].emplace_back(r - 1, d);
        G[r - 1].emplace_back(l - 1, -d);
    }

    vector<ll> pos(N, -INF);
    bool dfs(int v, int p, ll x) {
        if (pos[v] != -INF) {
            return pos[v] == x;
        }
        pos[v] = x;
        for (const auto& [to, dist] : G[v]) {
            if (to == p || !dfs(to, v, x + dist)) {
                return false;
            }
        }
        return true;
    }

    for (int i = 0; i < N; ++i) {
        if (pos[i] == -INF && !dfs(i, -1, 0)) {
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
