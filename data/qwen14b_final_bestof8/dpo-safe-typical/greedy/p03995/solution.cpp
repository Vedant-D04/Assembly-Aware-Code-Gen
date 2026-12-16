#include <cstdio>
#include <cstring>
#include <string>
#include <cmath>
#include <cassert>
#include <iostream>
#include <algorithm>
#include <stack>
#include <queue>
#include <vector>
#include <set>
#include <map>
#include <bitset>
using namespace std;

#define rep(i,n) for(int i=0;i<n;++i)

typedef long long ll;

const int MAXN = 100005;
const ll INF = 1e18;

int r, c, n;
ll minr = INF, minc = INF;
int x[MAXN], y[MAXN];
ll a[MAXN];
vector<pair<int, ll>> v[MAXN * 2]; // vertex
ll w[MAXN * 2]; // weight of vertex
bool visited[MAXN * 2];

void dfs(int to, ll weight) {
    visited[to] = true;
    w[to] = weight;
    if (to < r) minr = min(minr, w[to]);
    else minc = min(minc, w[to]);
    for (auto nxt : v[to]) {
        if (!visited[nxt.first]) dfs(nxt.first, nxt.second - weight);
    }
}

int main() {
    scanf("%d%d%d", &r, &c, &n);
    rep(i, n) {
        scanf("%d%d%lld", &x[i], &y[i], &a[i]);
        --x[i]; --y[i];
        v[x[i]].emplace_back(y[i] + r, a[i]);
        v[y[i] + r].emplace_back(x[i], a[i]);
    }
    rep(i, r + c) {
        if (!visited[i]) {
            minr = INF; minc = INF;
            dfs(i, 0);
            if (minr + minc < 0) {
                printf("No\n");
                return 0;
            }
        }
    }
    rep(i, n) {
        if (w[x[i]] + w[y[i] + r] != a[i]) {
            printf("No\n");
            return 0;
        }
    }
    printf("Yes\n");
    return 0;
}
