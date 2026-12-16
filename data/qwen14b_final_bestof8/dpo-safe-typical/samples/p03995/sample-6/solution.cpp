#include <cstdio>
#include <vector>
using namespace std;

#define INF 1e9

int main() {
    int R, C, N;
    scanf("%d%d%d", &R, &C, &N);

    vector<int> x(N), y(N);
    vector<long> a(N);
    vector<vector<pair<int, long>>> v(R + C);
    vector<long> w(R + C, INF);
    vector<bool> visited(R + C, false);

    for (int i = 0; i < N; ++i) {
        scanf("%d%d%ld", &x[i], &y[i], &a[i]);
        --x[i]; --y[i];
        v[x[i]].emplace_back(y[i] + R, a[i]);
        v[y[i] + R].emplace_back(x[i], a[i]);
    }

    for (int i = 0; i < R + C; ++i) {
        if (!visited[i]) {
            long minr = INF, minc = INF;
            vector<pair<int, long>> q{{i, 0}};
            while (!q.empty()) {
                auto [to, weight] = q.back(); q.pop_back();
                if (visited[to]) continue;
                visited[to] = true;
                w[to] = weight;
                if (to < R) minr = min(minr, weight);
                else minc = min(minc, weight);
                for (auto &[nxt, nxt_weight] : v[to]) {
                    if (!visited[nxt]) q.emplace_back(nxt, nxt_weight - weight);
                }
            }
            if (minr + minc < 0) {
                printf("No\n");
                return 0;
            }
        }
    }

    for (int i = 0; i < N; ++i) {
        if (w[x[i]] + w[y[i] + R] != a[i]) {
            printf("No\n");
            return 0;
        }
    }

    printf("Yes\n");
    return 0;
}
