#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <cmath>
#include <algorithm>

const int INF = 0x3f3f3f3f;

int n, m;
int hp[110], mp[110];
int dp[110][100010];

struct Spell {
    char name[20];
    int mp, damage;
    bool is_all;
} spell[110];

void solve() {
    for (int i = 1; i <= n; ++i) {
        for (int j = 1; j <= 100000; ++j) {
            dp[i][j] = INF;
        }
    }
    dp[0][0] = 0;
    
    for (int i = 1; i <= n; ++i) {
        for (int j = 0; j <= 100000; ++j) {
            if (dp[i-1][j] == INF) continue;
            for (int k = 1; k <= m; ++k) {
                if (spell[k].is_all) {
                    if (j + spell[k].mp <= 100000) {
                        dp[i][j + spell[k].mp] = std::min(dp[i][j + spell[k].mp], dp[i-1][j] + spell[k].mp);
                    }
                } else {
                    if (j + spell[k].mp <= 100000 && hp[i] - spell[k].damage > 0) {
                        dp[i][j + spell[k].mp] = std::min(dp[i][j + spell[k].mp], dp[i-1][j] + spell[k].mp);
                    }
                }
            }
        }
    }
    
    int ans = INF;
    for (int j = 0; j <= 100000; ++j) {
        if (dp[n][j] != INF) {
            ans = std::min(ans, j);
        }
    }
    
    printf("%d\n", ans);
}

int main() {
    while (scanf("%d", &n) != EOF) {
        if (n == 0) break;
        for (int i = 1; i <= n; ++i) {
            scanf("%d", &hp[i]);
        }
        scanf("%d", &m);
        for (int i = 1; i <= m; ++i) {
            scanf("%s%d%s%d", spell[i].name, &spell[i].mp, spell[i].is_all ? "All" : "Single", &spell[i].damage);
            spell[i].is_all = (strcmp(spell[i].is_all, "All") == 0);
        }
        solve();
    }
    return 0;
}
