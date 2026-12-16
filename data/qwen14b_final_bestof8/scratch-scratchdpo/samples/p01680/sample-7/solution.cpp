#include <cstdio>
#include <cstring>

#define MAXN 100005
#define MOD 1000000007

int N, M;
int head[MAXN], next[MAXN << 1], to[MAXN << 1], tot;
int vis[MAXN];
long long ans;

void add(int x, int y) {
    to[++tot] = y;
    next[tot] = head[x];
    head[x] = tot;
}

void dfs(int x) {
    if (vis[x]) return;
    vis[x] = 1;
    for (int i = head[x]; i; i = next[i]) {
        dfs(to[i]);
    }
}

int main() {
    while (scanf("%d%d", &N, &M) && N && M) {
        memset(head, 0, sizeof(head));
        memset(vis, 0, sizeof(vis));
        tot = 0;
        ans = 0;
        
        for (int i = 1; i <= M; i++) {
            int a, b;
            scanf("%d%d", &a, &b);
            add(a, b);
            add(b, a);
        }
        
        for (int i = 1; i <= N; i++) {
            if (!vis[i]) {
                dfs(i);
                ans = (ans + (1LL << (i - 1))) % MOD;
            }
        }
        
        printf("%lld\n", ans);
    }
    return 0;
}
