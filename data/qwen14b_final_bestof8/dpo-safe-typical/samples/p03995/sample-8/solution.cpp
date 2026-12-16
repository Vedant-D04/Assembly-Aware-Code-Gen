#include <cstdio>
#include <vector>
#include <algorithm>
#include <limits>

#define MAXN 100000
#define INF std::numeric_limits<long>::max()

int r, c, n;
long minr = INF, minc = INF;
std::vector<int> x, y;
std::vector<long> a;
std::vector<std::vector<std::pair<int, long>>> v;
std::vector<long> w(INF);
std::vector<bool> visited;

inline void dfs(int to, long weight) {
    visited[to] = true;
    w[to] = weight;
    if (to < r) minr = std::min(minr, w[to]);
    else minc = std::min(minc, w[to]);
    for (auto &nxt : v[to]) {
        if (!visited[nxt.first]) dfs(nxt.first, nxt.second - weight);
    }
}

int main() {
    scanf("%d %d %d", &r, &c, &n);
    x.resize(n);
    y.resize(n);
    a.resize(n);
    v.resize(r + c);

    for (int i = 0; i < n; ++i) {
        scanf("%d %d %ld", &x[i], &y[i], &a[i]);
        x[i]--; y[i]--;
        v[x[i]].emplace_back(y[i] + r, a[i]);
        v[y[i] + r].emplace_back(x[i], a[i]);
    }

    visited.resize(r + c, false);
    for (int i = 0; i < r + c; ++i) {
        if (!visited[i]) {
            minr = INF; minc = INF;
            dfs(i, 0);
            if (minr + minc < 0) {
                printf("No\n");
                return 0;
            }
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
