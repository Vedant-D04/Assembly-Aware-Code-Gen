#include <bits/stdc++.h>
using namespace std;

struct Edge {
    int u, v, w;
};

bool cmp(Edge e1, Edge e2) {
    return e1.w < e2.w;
}

int find(vector<int> &parent, int i) {
    if (parent[i] == i) return i;
    return parent[i] = find(parent, parent[i]);
}

void unionSet(vector<int> &parent, vector<int> &rank, int x, int y) {
    int rootX = find(parent, x);
    int rootY = find(parent, y);
    if (rootX != rootY) {
        if (rank[rootX] > rank[rootY]) {
            parent[rootY] = rootX;
        } else if (rank[rootX] < rank[rootY]) {
            parent[rootX] = rootY;
        } else {
            parent[rootY] = rootX;
            rank[rootX]++;
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int N, M, K;
    cin >> N >> M >> K;

    vector<int> color(N + 1, 0);
    for (int i = 1; i <= N; ++i) {
        cin >> color[i];
    }

    vector<Edge> edges(M);
    for (int i = 0; i < M; ++i) {
        cin >> edges[i].u >> edges[i].v >> edges[i].w;
    }

    sort(edges.begin(), edges.end(), cmp);

    vector<int> parent(K + 1);
    vector<int> rank(K + 1, 0);
    for (int i = 1; i <= K; ++i) {
        parent[i] = i;
    }

    long long mstWeight = 0;
    int edgesInMST = 0;

    for (auto &edge : edges) {
        int u = edge.u, v = edge.v, w = edge.w;
        int colorU = color[u], colorV = color[v];

        if (colorU == 0) {
            if (colorV == 0) {
                // Both vertices are unpainted, try all combinations
                for (int c = 1; c <= K; ++c) {
                    for (int d = 1; d <= K; ++d) {
                        if (c != d) {
                            int rootC = find(parent, c);
                            int rootD = find(parent, d);
                            if (rootC != rootD) {
                                unionSet(parent, rank, rootC, rootD);
                                mstWeight += w;
                                edgesInMST++;
                            }
                        }
                    }
                }
            } else {
                // Only u is unpainted
                int rootV = find(parent, colorV);
                for (int c = 1; c <= K; ++c) {
                    if (c != colorV) {
                        int rootC = find(parent, c);
                        if (rootC != rootV) {
                            unionSet(parent, rank, rootC, rootV);
                            mstWeight += w;
                            edgesInMST++;
                        }
                    }
                }
            }
        } else if (colorV == 0) {
            // Only v is unpainted
            int rootU = find(parent, colorU);
            for (int d = 1; d <= K; ++d) {
                if (d != colorU) {
                    int rootD = find(parent, d);
                    if (rootD != rootU) {
                        unionSet(parent, rank, rootU, rootD);
                        mstWeight += w;
                        edgesInMST++;
                    }
                }
            }
        } else {
            // Both vertices are painted
            if (colorU != colorV) {
                int rootU = find(parent, colorU);
                int rootV = find(parent, colorV);
                if (rootU != rootV) {
                    unionSet(parent, rank, rootU, rootV);
                    mstWeight += w;
                    edgesInMST++;
                }
            }
        }
    }

    if (edgesInMST < K - 1) {
        cout << -1 << "\n";
    } else {
        cout << mstWeight << "\n";
    }

    return 0;
}
