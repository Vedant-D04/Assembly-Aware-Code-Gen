#include <cstdio>
#include <vector>
#include <functional>

using namespace std;
using ll = long long;

struct Edge {
    int to;
    ll dist;
};

bool solve() {
    int N, M;
    scanf("%d%d", &N, &M);
    vector<vector<Edge>> G(N);
    int l[M], r[M];
    ll d[M];
    
    for (int i = 0; i < M; ++i) {
        scanf("%d%d%lld", &l[i], &r[i], &d[i]);
        l[i]--; r[i]--;
    }

    for (int i = 0; i < M; ++i) {
        G[l[i]].push_back(Edge{r[i], d[i]});
        G[r[i]].push_back(Edge{l[i], -d[i]});
    }

    vector<ll> pos(N, -1);
    function<bool(int, int, ll)> dfs = [&](int v, int p, ll x) {
        if (pos[v] != -1) {
            if (pos[v] != x) return false;
            else return true;
        }
        pos[v] = x;
        for (auto e : G[v]) {
            if (e.to == p) continue;
            if (!dfs(e.to, v, x + e.dist)) return false;
        }
        return true;
    };

    for (int i = 0; i < N; ++i) {
        if (pos[i] == -1) {
            if (!dfs(i, -1, 0)) return false;
        }
    }

    return true;
}

int main() {
    printf("%s\n", solve() ? "Yes" : "No");
    return 0;
}
