#include <cstdio>
#include <cstring>
#include <vector>
#include <algorithm>
#include <set>

using namespace std;

#define rep(i, n) for(int i = 0; i < (n); ++i)
#define FOR(i, a, b) for(int i = (a); i < (b); ++i)

typedef long long ll;

const int MAXN = 100005;

int R, C, N;
int X[MAXN], Y[MAXN];
ll A[MAXN];
vector<pair<int, ll>> adj[MAXN];

ll weight[MAXN];
bool visited[MAXN];

void dfs(int u, ll w) {
    visited[u] = true;
    weight[u] = w;
    for(auto &[v, cost] : adj[u]) {
        if(!visited[v]) dfs(v, w - cost);
    }
}

int main() {
    scanf("%d%d%d", &R, &C, &N);
    rep(i, N) scanf("%d%d%lld", X+i, Y+i, A+i);
    
    rep(i, N) {
        --X[i]; --Y[i];
        adj[X[i]].emplace_back(Y[i]+R, A[i]);
        adj[Y[i]+R].emplace_back(X[i], A[i]);
    }
    
    rep(u, R+C) {
        if(!visited[u]) {
            dfs(u, 0);
        }
    }
    
    bool ok = true;
    rep(i, N) {
        if(weight[X[i]] + weight[Y[i]+R] != A[i]) {
            ok = false;
            break;
        }
    }
    
    printf("%s\n", ok ? "Yes" : "No");
    return 0;
}
