#include <cstdio>
#include <cstdlib>
#include <cstring>

using ll = long long;
const ll INF = 1LL << 60;

struct Edge {
    int to;
    ll dist;
};

bool solve() {
    ll N, M;
    scanf("%lld %lld", &N, &M);

    struct Edge** G = (Edge**)malloc(N * sizeof(Edge*));
    int* edge_count = (int*)calloc(N, sizeof(int));

    for (int i = 0; i < N; ++i) {
        G[i] = (Edge*)malloc(M * sizeof(Edge));
    }

    int l, r;
    ll d;
    for (int i = 0; i < M; ++i) {
        scanf("%d %d %lld", &l, &r, &d);
        l--; r--;
        G[l][edge_count[l]].to = r;
        G[l][edge_count[l]].dist = d;
        edge_count[l]++;
        G[r][edge_count[r]].to = l;
        G[r][edge_count[r]].dist = -d;
        edge_count[r]++;
    }

    ll* pos = (ll*)calloc(N, sizeof(ll));
    bool* visited = (bool*)calloc(N, sizeof(bool));

    bool dfs(int v, int p, ll x) {
        if (visited[v]) {
            if (pos[v] != x) return false;
            else return true;
        }
        visited[v] = true;
        pos[v] = x;
        for (int i = 0; i < edge_count[v]; ++i) {
            if (G[v][i].to == p) continue;
            if (!dfs(G[v][i].to, v, x + G[v][i].dist)) return false;
        }
        return true;
    }

    for (int i = 0; i < N; ++i) {
        if (!visited[i]) {
            if (!dfs(i, -1, 0)) {
                free(G);
                free(edge_count);
                free(pos);
                free(visited);
                return false;
            }
        }
    }

    free(G);
    free(edge_count);
    free(pos);
    free(visited);
    return true;
}

int main() {
    printf("%s\n", solve() ? "Yes" : "No");
    return 0;
}
