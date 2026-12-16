#include <bits/stdc++.h>
using namespace std;

const int MAXN = 2e5 + 5;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;

    // Adjacency list represented as a flat array
    int adj[MAXN * 2], adj_size[MAXN];
    memset(adj_size, 0, sizeof(adj_size));

    int a, b;
    for (int i = 0; i < n - 1; ++i) {
        cin >> a >> b;
        --a; --b;
        adj[adj_size[a]++] = b;
        adj[adj_size[b]++] = a;
    }

    // Increment array
    int cnt[MAXN] = {0};

    int p, x;
    for (int i = 0; i < q; ++i) {
        cin >> p >> x;
        --p;
        cnt[p] += x;
    }

    // BFS traversal using an array-based stack
    int dist[MAXN], stack[MAXN];
    memset(dist, -1, sizeof(dist));
    int top = 0;
    stack[top++] = 0;
    dist[0] = 0;

    while (top > 0) {
        int v = stack[--top];
        for (int i = 0; i < adj_size[v]; ++i) {
            int nv = adj[v * 2 + i];
            if (dist[nv] == -1) {
                dist[nv] = dist[v] + 1;
                cnt[nv] += cnt[v];
                stack[top++] = nv;
            }
        }
    }

    for (int i = 0; i < n; ++i) {
        cout << cnt[i] << ' ';
    }
    cout << '\n';

    return 0;
}
