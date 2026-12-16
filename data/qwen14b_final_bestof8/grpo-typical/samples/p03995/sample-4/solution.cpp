#include <cstdio>
#include <vector>
#include <limits>

using namespace std;

const int INF = numeric_limits<int>::max();

int main() {
    int r, c, n;
    scanf("%d %d %d", &r, &c, &n);

    vector<int> x(n), y(n);
    vector<long> a(n);
    vector<pair<int, long>> v[r + c];
    vector<int> w(r + c, INF);
    vector<bool> visited(r + c, false);

    for (int i = 0; i < n; ++i) {
        scanf("%d %d %ld", &x[i], &y[i], &a[i]);
        --x[i]; --y[i];
        v[x[i]].emplace_back(y[i] + r, a[i]);
        v[y[i] + r].emplace_back(x[i], a[i]);
    }

    auto dfs = [&](auto&& dfs, int to, int weight) -> void {
        visited[to] = true;
        w[to] = weight;
        if (to < r) {
            if (w[to] < 0) {
                printf("No\n");
                exit(0);
            }
        } else {
            if (w[to] < 0) {
                printf("No\n");
                exit(0);
            }
        }
        for (const auto& nxt : v[to]) {
            if (!visited[nxt.first]) {
                dfs(dfs, nxt.first, nxt.second - weight);
            }
        }
    };

    for (int i = 0; i < r + c; ++i) {
        if (!visited[i]) {
            dfs(dfs, i, 0);
        }
    }

    for (int i = 0; i < n; ++i) {
        if (w[x[i]] + w[y[i] + r] != a[i]) {
            printf("No\n");
            return 0;
        }
    }

    printf("Yes\n");
    return 0;
}
