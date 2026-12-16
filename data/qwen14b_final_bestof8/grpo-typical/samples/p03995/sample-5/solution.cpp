#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <climits>

#define INF LLONG_MAX
#define MAX_N 100000

typedef long long ll;

int r, c, n;
ll minr, minc;
int x[MAX_N], y[MAX_N];
ll a[MAX_N];
ll w[MAX_N];
bool visited[MAX_N];

void dfs(int to, ll weight) {
    visited[to] = true;
    w[to] = weight;

    if (to < r) minr = (w[to] < minr) ? w[to] : minr;
    else minc = (w[to] < minc) ? w[to] : minc;

    for (int i = 0; i < n; ++i) {
        if (x[i] == to || y[i] + r == to) {
            int nxt = (x[i] == to) ? y[i] + r : x[i];
            if (!visited[nxt]) dfs(nxt, a[i] - weight);
        }
    }
}

int main() {
    scanf("%d%d%d", &r, &c, &n);

    for (int i = 0; i < n; ++i) {
        scanf("%d%d%lld", &x[i], &y[i], &a[i]);
        --x[i]; --y[i];
    }

    memset(visited, 0, sizeof(visited));
    memset(w, -1, sizeof(w));

    for (int i = 0; i < n; ++i) {
        if (!visited[x[i]]) {
            minr = INF; minc = INF;
            dfs(x[i], 0);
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
