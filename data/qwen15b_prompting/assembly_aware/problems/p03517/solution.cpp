#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

const int MAX_N = 1e5 + 5;
const int MAX_K = 1e5 + 5;
const int INF = 1e9;

struct Edge {
    int u, v, w;
};

int n, m, k;
vector<Edge> edges;
vector<vector<int>> adj(MAX_N);
vector<int> parent(MAX_N), rank(MAX_N);

void init() {
    for (int i = 1; i <= n; ++i) {
        parent[i] = i;
        rank[i] = 0;
    }
}

int find(int x) {
    if (parent[x] != x) {
        parent[x] = find(parent[x]);
    }
    return parent[x];
}

bool union_set(int x, int y) {
    int px = find(x), py = find(y);
    if (px == py) return false;
    if (rank[px] > rank[py]) swap(px, py);
    parent[py] = px;
    if (rank[px] == rank[py]) rank[px]++;
    return true;
}

long long kruskal() {
    sort(edges.begin(), edges.end(), [](const Edge& e1, const Edge& e2) {
        return e1.w < e2.w;
    });

    long long total_weight = 0;
    for (auto& e : edges) {
        if (union_set(e.u, e.v)) {
            total_weight += e.w;
        }
    }

    // Check if the graph is connected
    for (int i = 1; i <= n; ++i) {
        if (find(i) != find(1)) {
            return -1;
        }
    }

    return total_weight;
}

int main() {
    cin >> n >> m >> k;
    for (int i = 1; i <= n; ++i) {
        cin >> c[i];
    }
    for (int i = 1; i <= m; ++i) {
        cin >> a[i] >> b[i] >> w[i];
        edges.push_back({a[i], b[i], w[i]});
    }

    init();
    cout << kruskal() << endl;

    return 0;
}
