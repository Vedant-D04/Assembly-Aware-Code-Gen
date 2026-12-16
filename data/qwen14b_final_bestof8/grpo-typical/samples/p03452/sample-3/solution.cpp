#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const ll INF = 1LL<<60;

struct Edge {
    int to;
    ll dist;
};

inline bool solve(const int N, const int M, const vector<int>& L, const vector<int>& R, const vector<ll>& D) {
    vector<vector<Edge>> G(N);
    for (int i = 0; i < M; ++i) {
        G[L[i]-1].push_back({R[i]-1, D[i]});
        G[R[i]-1].push_back({L[i]-1, -D[i]});
    }

    vector<ll> pos(N, -INF);
    function<bool(int, int, ll)> dfs = [&](int v, int p, ll x) {
        if (pos[v] != -INF) {
            return pos[v] == x;
        }
        pos[v] = x;
        for (const auto& e : G[v]) {
            if (e.to == p) continue;
            if (!dfs(e.to, v, x + e.dist)) return false;
        }
        return true;
    };

    for (int i = 0; i < N; ++i) {
        if (pos[i] == -INF && !dfs(i, -1, 0)) return false;
    }

    return true;
}

int main() {
    int N, M;
    cin >> N >> M;
    vector<int> L(M), R(M);
    vector<ll> D(M);
    for (int i = 0; i < M; ++i) {
        cin >> L[i] >> R[i] >> D[i];
    }
    string ans = solve(N, M, L, R, D) ? "Yes" : "No";
    cout << ans << "\n";
    return 0;
}
