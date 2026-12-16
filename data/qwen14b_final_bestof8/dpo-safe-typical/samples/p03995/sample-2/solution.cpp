#include <cstdio>
#include <vector>
#include <numeric>
#include <algorithm>

using namespace std;

int main() {
    int R, C, N;
    scanf("%d%d%d", &R, &C, &N);

    vector<int> x(N), y(N);
    vector<long long> a(N);
    for (int i = 0; i < N; ++i) {
        scanf("%d%d%lld", &x[i], &y[i], &a[i]);
        --x[i]; --y[i];
    }

    vector<vector<pair<int, long long>>> adj(R + C);
    for (int i = 0; i < N; ++i) {
        adj[x[i]].emplace_back(y[i] + R, a[i]);
        adj[y[i] + R].emplace_back(x[i], a[i]);
    }

    vector<long long> w(R + C, 0);
    vector<bool> visited(R + C, false);

    auto dfs = [&](auto &&dfs, int u, long long weight) -> bool {
        visited[u] = true;
        w[u] = weight;

        for (const auto &[v, val] : adj[u]) {
            if (!visited[v]) {
                if (!dfs(dfs, v, weight - val)) return false;
            } else if (w[v] + val != weight) {
                return false;
            }
        }
        return true;
    };

    for (int i = 0; i < R + C; ++i) {
        if (!visited[i] && !dfs(dfs, i, 0)) {
            printf("No\n");
            return 0;
        }
    }

    printf("Yes\n");
    return 0;
}
