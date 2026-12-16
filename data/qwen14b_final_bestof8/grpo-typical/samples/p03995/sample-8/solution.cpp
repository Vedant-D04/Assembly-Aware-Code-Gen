#include <cstdio>
#include <vector>
#include <algorithm>
#include <climits>

using namespace std;

#define rep(i, n) for(int i = 0; i < (n); ++i)

const int INF = INT_MAX;

int main() {
    int R, C, N;
    scanf("%d %d %d", &R, &C, &N);

    vector<int> X(N), Y(N);
    vector<long long> A(N);

    rep(i, N) {
        scanf("%d %d %lld", &X[i], &Y[i], &A[i]);
        --X[i]; --Y[i];
    }

    vector<vector<pair<int, long long>>> graph(R + C);
    vector<long long> weights(R + C, INF);
    vector<bool> visited(R + C, false);

    rep(i, N) {
        graph[X[i]].emplace_back(Y[i] + R, A[i]);
        graph[Y[i] + R].emplace_back(X[i], A[i]);
    }

    auto dfs = [&](auto&& self, int node, long long weight) -> void {
        visited[node] = true;
        weights[node] = weight;

        if (node < R) {
            weights[node] = min(weights[node], weight);
        } else {
            weights[node - R] = min(weights[node - R], weight);
        }

        for (auto [neighbor, edgeWeight] : graph[node]) {
            if (!visited[neighbor]) {
                self(self, neighbor, edgeWeight - weight);
            }
        }
    };

    for (int i = 0; i < R + C; ++i) {
        if (!visited[i]) {
            dfs(dfs, i, 0);
        }
    }

    rep(i, N) {
        if (weights[X[i]] + weights[Y[i] + R] != A[i]) {
            printf("No\n");
            return 0;
        }
    }

    printf("Yes\n");
    return 0;
}
