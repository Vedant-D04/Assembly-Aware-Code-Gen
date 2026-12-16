#include <bits/stdc++.h>
using namespace std;

const int MAXN = 100000;
const int MAXM = 200000;

int N, M;
int to[MAXM], dist[MAXM];
int head[MAXN], next[MAXM];
int deg[MAXN];
bool visited[MAXN];

void add_edge(int u, int v, int d) {
    to[M] = v;
    dist[M] = d;
    next[M] = head[u];
    head[u] = M++;
}

bool dfs(int u, int x) {
    if (visited[u]) return true;
    visited[u] = true;
    for (int i = head[u]; ~i; i = next[i]) {
        int v = to[i];
        int d = dist[i];
        if (!dfs(v, x - d)) return false;
    }
    return true;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    cin >> N >> M;
    fill(head, head + N, -1);
    for (int i = 0; i < M; ++i) {
        int l, r, d;
        cin >> l >> r >> d;
        --l; --r;
        add_edge(l, r, d);
        add_edge(r, l, -d);
    }

    bool possible = true;
    for (int i = 0; i < N && possible; ++i) {
        if (!visited[i]) {
            possible &= dfs(i, 0);
        }
    }

    cout << (possible ? "Yes\n" : "No\n");

    return 0;
}
