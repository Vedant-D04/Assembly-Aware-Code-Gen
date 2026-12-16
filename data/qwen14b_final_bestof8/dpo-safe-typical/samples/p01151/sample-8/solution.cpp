#include <bits/stdc++.h>
using namespace std;

const int MAXN = 52;
const int MAXRANK = 14;
int a[MAXRANK], ans[MAXN], c;
bool mem[1 << 12];

int cal() {
    int res = 0;
    for (int i = 1; i < MAXRANK; i++) res = (res * 5 + a[i]) % (1 << 12);
    return res;
}

bool dfs(int s, int d) {
    if (d == c) return true;
    int y = cal();
    if (mem[y]) return false;
    mem[y] = true;
    for (int i = MAXRANK - 1; i > 0; i--) {
        if (a[i] && s % i == 0) {
            ans[d] = i;
            a[i]--;
            if (dfs(s / i, d + 1)) return true;
            a[i]++;
        }
    }
    return false;
}

int main() {
    while (cin >> c && c) {
        memset(a, 0, sizeof(a));
        memset(mem, 0, sizeof(mem));
        for (int i = 0, b; i < c; i++) scanf("%d", &b), a[b]++, c += b;
        if (dfs(c, 0)) {
            for (int i = c - 1; i >= 0; i--)
                printf("%s%d", i != c - 1 ? " " : "", ans[i]);
        } else printf("No");
        printf("\n");
    }
    return 0;
}
