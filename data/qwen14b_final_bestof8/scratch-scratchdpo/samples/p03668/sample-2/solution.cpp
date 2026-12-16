#include <cstdio>
#include <cstring>

int n;
int fa[100010];
int dep[100010];

int getf(int x) {
    return fa[x] == x ? x : fa[x] = getf(fa[x]);
}

int main() {
    scanf("%d", &n);
    for (int i = 1; i <= n; ++i)
        fa[i] = i;
    for (int i = 1; i < n; ++i) {
        int x, y;
        scanf("%d%d", &x, &y);
        fa[getf(y)] = getf(x);
    }
    for (int i = 1; i <= n; ++i)
        ++dep[getf(i)];
    int cnt = 0;
    for (int i = 1; i <= n; ++i)
        if (dep[i] >= 2)
            ++cnt;
    printf(cnt & 1 ? "Alice\n" : "Bob\n");
}
