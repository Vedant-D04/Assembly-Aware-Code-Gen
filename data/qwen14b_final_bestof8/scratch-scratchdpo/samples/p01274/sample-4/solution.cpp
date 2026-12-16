#include <cstdio>
#include <cstring>
#include <vector>
#include <algorithm>

using namespace std;

const int INF = 1e9 + 7;

struct Spell {
    char name[20];
    int mp;
    bool target; // true for Single, false for All
    int damage;
};

int main() {
    int n;
    while (scanf("%d", &n) != EOF && n > 0) {
        vector<int> hp(n);
        for (int i = 0; i < n; i++) {
            scanf("%d", &hp[i]);
        }
        
        int m;
        scanf("%d", &m);
        vector<Spell> spells(m);
        for (int i = 0; i < m; i++) {
            scanf("%s %d %s %d", spells[i].name, &spells[i].mp, spells[i].target == 0 ? "All" : "Single", &spells[i].damage);
            spells[i].target = (strcmp(spells[i].target, "Single") == 0);
        }
        
        int dp[1 << n];
        for (int i = 0; i < (1 << n); i++) {
            dp[i] = INF;
        }
        dp[0] = 0;
        
        for (int i = 0; i < (1 << n); i++) {
            if (dp[i] == INF) continue;
            for (int j = 0; j < m; j++) {
                int new_dp = dp[i];
                if (spells[j].target) {
                    for (int k = 0; k < n; k++) {
                        if ((i & (1 << k)) == 0) {
                            int new_hp = max(0, hp[k] - spells[j].damage);
                            int new_state = i | (1 << k);
                            new_dp = min(new_dp, dp[new_state] + spells[j].mp);
                        }
                    }
                } else {
                    int new_state = i;
                    bool all_defeated = true;
                    for (int k = 0; k < n; k++) {
                        if ((i & (1 << k)) == 0) {
                            int new_hp = max(0, hp[k] - spells[j].damage);
                            if (new_hp > 0) {
                                new_state |= (1 << k);
                                all_defeated = false;
                            }
                        }
                    }
                    if (all_defeated) {
                        new_state = (1 << n) - 1;
                    }
                    new_dp = min(new_dp, dp[new_state] + spells[j].mp);
                }
                dp[i] = new_dp;
            }
        }
        
        printf("%d\n", dp[(1 << n) - 1]);
    }
    
    return 0;
}
