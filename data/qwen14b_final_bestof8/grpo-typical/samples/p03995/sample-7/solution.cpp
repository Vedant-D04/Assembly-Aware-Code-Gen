#include <cstdio>
#include <vector>

using namespace std;

typedef long long ll;

const int MAXN = 100000;
const ll INF = 1e18;

int r, c, n;
vector<int> x, y;
vector<ll> a;
ll w[MAXN * 2];
bool visited[MAXN * 2];

void dfs(int u, ll weight) {
    visited[u] = true;
    w[u] = weight;
    if (u < r) {
        for (int v : x) {
            if (!visited[v + r] && w[v + r] == INF) {
                dfs(v + r, weight + a[x.size()]);
            }
        }
    } else {
        for (int v : y) {
            if (!visited[v] && w[v] == INF) {
                dfs(v, weight - a[x.size()]);
            }
        }
    }
}

int main() {
    scanf("%d %d %d", &r, &c, &n);
    x.resize(n);
    y.resize(n);
    a.resize(n);
    for (int i = 0; i < n; ++i) {
        scanf("%d %d %lld", &x[i], &y[i], &a[i]);
        --x[i];
        --y[i];
    }

    fill(w, w + r + c, INF);
    for (int i = 0; i < r; ++i) {
        if (w[i] == INF) {
            dfs(i, 0);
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
