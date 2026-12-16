#include <cstdio>
#include <vector>
#include <algorithm>

using namespace std;

struct Edge {
    int u, v, weight;
    bool operator<(const Edge &other) const {
        return weight < other.weight;
    }
};

int find(int parent[], int i) {
    if (parent[i] == -1) return i;
    return parent[i] = find(parent, parent[i]);
}

void unionSet(int parent[], int rank[], int x, int y) {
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
    int N, M, K;
    scanf("%d %d %d", &N, &M, &K);

    vector<int> color(N + 1);
    for (int i = 1; i <= N; ++i) {
        scanf("%d", &color[i]);
    }

    vector<Edge> edges(M);
    for (int i = 0; i < M; ++i) {
        scanf("%d %d %d", &edges[i].u, &edges[i].v, &edges[i].weight);
    }

    // Sort edges by weight
    sort(edges.begin(), edges.end());

    // Array to keep track of the color assignment
    vector<bool> usedColor(K + 1, false);
    vector<int> assignedColor(N + 1, -1);

    // Assign colors to unpainted vertices
    for (int i = 1; i <= N; ++i) {
        if (color[i] == 0) {
            for (int j = 1; j <= K; ++j) {
                if (!usedColor[j]) {
                    assignedColor[i] = j;
                    usedColor[j] = true;
                    break;
                }
            }
        } else {
            assignedColor[i] = color[i];
            usedColor[color[i]] = true;
        }
    }

    // Check if we can form a connected graph with K colors
    if (count(usedColor.begin() + 1, usedColor.end(), true) != K) {
        printf("-1\n");
        return 0;
    }

    // Kruskal's algorithm to find MST
    int parent[K + 1], rank[K + 1];
    for (int i = 1; i <= K; ++i) {
        parent[i] = -1;
        rank[i] = 0;
    }

    long long mstWeight = 0;
    int edgesCount = 0;

    for (const auto &edge : edges) {
        int uColor = assignedColor[edge.u];
        int vColor = assignedColor[edge.v];
        if (find(parent, uColor) != find(parent, vColor)) {
            unionSet(parent, rank, uColor, vColor);
            mstWeight += edge.weight;
            edgesCount++;
            if (edgesCount == K - 1) break;
        }
    }

    if (edgesCount < K - 1) {
        printf("-1\n");
    } else {
        printf("%lld\n", mstWeight);
    }

    return 0;
}
