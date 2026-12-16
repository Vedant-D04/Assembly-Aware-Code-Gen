#include <cstdio>
#include <cstring>
#include <vector>
#include <algorithm>

const int INF = 1e9;

struct Spell {
    std::string name;
    int mp;
    bool is_all;
    int damage;
};

int main() {
    int n;
    while (scanf("%d", &n) && n != 0) {
        std::vector<int> hp(n);
        for (int i = 0; i < n; ++i) {
            scanf("%d", &hp[i]);
        }

        int m;
        scanf("%d", &m);
        std::vector<Spell> spells(m);
        for (int i = 0; i < m; ++i) {
            char target[10];
            scanf(" %s %d %s %d", spells[i].name.data(), &spells[i].mp, target, &spells[i].damage);
            spells[i].is_all = (strcmp(target, "All") == 0);
        }

        int dp[1 << n][101];
        for (int i = 0; i < (1 << n); ++i) {
            for (int j = 0; j <= 100; ++j) {
                dp[i][j] = INF;
            }
        }
        dp[0][0] = 0;

        for (int mask = 0; mask < (1 << n); ++mask) {
            for (int j = 0; j <= 100; ++j) {
                if (dp[mask][j] == INF) continue;
                for (int k = 0; k < m; ++k) {
                    if (j + spells[k].mp > 100) continue;
                    int new_mask = mask;
                    int cost = dp[mask][j] + spells[k].mp;
                    if (spells[k].is_all) {
                        bool all_defeated = true;
                        for (int i = 0; i < n; ++i) {
                            if ((mask & (1 << i)) == 0 && hp[i] > spells[k].damage) {
                                all_defeated = false;
                            }
                        }
                        if (all_defeated) {
                            dp[(1 << n) - 1][j + spells[k].mp] = std::min(dp[(1 << n) - 1][j + spells[k].mp], cost);
                        }
                    } else {
                        for (int i = 0; i < n; ++i) {
                            if ((mask & (1 << i)) == 0 && hp[i] > spells[k].damage) {
                                new_mask |= (1 << i);
                            }
                        }
                        dp[new_mask][j + spells[k].mp] = std::min(dp[new_mask][j + spells[k].mp], cost);
                    }
                }
            }
        }

        int result = INF;
        for (int j = 0; j <= 100; ++j) {
            result = std::min(result, dp[(1 << n) - 1][j]);
        }
        printf("%d\n", result);
    }
    return 0;
}
