#include <cstdio>
#include <vector>
#include <limits>

using namespace std;

#define INF numeric_limits<long>::max()

int main() {
    int R, C, N;
    scanf("%d %d %d", &R, &C, &N);

    vector<int> x(N), y(N);
    vector<long> a(N);
    for (int i = 0; i < N; ++i) {
        scanf("%d %d %ld", &x[i], &y[i], &a[i]);
        x[i]--; y[i]--;
    }

    vector<vector<pair<int, long>>> adj(R + C);
    for (int i = 0; i < N; ++i) {
        adj[x[i]].emplace_back(y[i] + R, a[i]);
        adj[y[i] + R].emplace_back(x[i], a[i]);
    }

    vector<long> weights(R + C, INF);
    vector<bool> visited(R + C, false);

    auto dfs = [&weights, &visited, &adj](int node, long weight) -> bool {
        if (weights[node] != INF && weights[node] != weight) {
            return false;
        }
        weights[node] = weight;
        visited[node] = true;

        for (const auto& [neighbor, edge_weight] : adj[node]) {
            if (!visited[neighbor] && !dfs(neighbor, weight - edge_weight)) {
                return false;
            }
        }
        return true;
    };

    for (int i = 0; i < R + C; ++i) {
        if (!visited[i] && !dfs(i, 0)) {
            printf("No\n");
            return 0;
        }
    }

    for (int i = 0; i < N; ++i) {
        if (weights[x[i]] + weights[y[i] + R] != a[i]) {
            printf("No\n");
            return 0;
        }
    }

    printf("Yes\n");
    return 0;
}
