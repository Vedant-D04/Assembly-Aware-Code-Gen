#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

const int N = 2e5 + 5;

struct Edge {
    int u, v, w;
    bool operator<(const Edge& other) const {
        return w < other.w;
    }
};

int n, m, k, c[N];
int newID[N];
vector<Edge> edges, mstEdges;
int parent[N];
int rank[N];

int find(int x) {
    if (parent[x] != x) {
        parent[x] = find(parent[x]);
    }
    return parent[x];
}

void union_sets(int x, int y) {
    x = find(x);
    y = find(y);
    if (rank[x] < rank[y]) {
        parent[x] = y;
    } else if (rank[x] > rank[y]) {
        parent[y] = x;
    } else {
        parent[y] = x;
        rank[x]++;
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    cin >> n >> m >> k;
    for (int i = 0; i < n; ++i) {
        cin >> c[i];
        if (c[i] == 0) {
            newID[i] = k + i;
        } else {
            newID[i] = c[i] - 1;
        }
    }

    edges.resize(m);
    for (int i = 0; i < m; ++i) {
        cin >> edges[i].u >> edges[i].v >> edges[i].w;
        --edges[i].u;
        --edges[i].v;
    }

    sort(edges.begin(), edges.end());

    for (int i = 0; i < k + n; ++i) {
        parent[i] = i;
        rank[i] = 0;
    }

    int numComponents = k + n;
    ll totalWeight = 0;
    for (const auto& edge : edges) {
        int u = newID[edge.u];
        int v = newID[edge.v];
        if (find(u) != find(v)) {
            union_sets(u, v);
            totalWeight += edge.w;
            --numComponents;
            if (numComponents == k) {
                break;
            }
        }
    }

    if (numComponents > k) {
        cout << "-1\n";
    } else {
        cout << totalWeight << "\n";
    }

    return 0;
}
