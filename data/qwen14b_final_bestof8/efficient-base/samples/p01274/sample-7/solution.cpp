#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <climits>

using namespace std;

struct Spell {
    string name;
    int mp;
    bool target; // true for All, false for Single
    int damage;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    while (cin >> n && n > 0) {
        vector<int> hp(n);
        for (int i = 0; i < n; ++i) {
            cin >> hp[i];
        }

        int m;
        cin >> m;
        vector<Spell> spells(m);
        for (int i = 0; i < m; ++i) {
            cin >> spells[i].name >> spells[i].mp >> spells[i].target >> spells[i].damage;
        }

        // Dynamic programming table
        const int INF = INT_MAX / 2;
        vector<vector<int>> dp(n + 1, vector<int>(n * 100001 + 1, INF));
        dp[0][0] = 0;

        for (int i = 0; i < n; ++i) {
            for (int j = 0; j <= n * 100000; ++j) {
                if (dp[i][j] == INF) continue;

                for (const auto& spell : spells) {
                    if (spell.target) { // All monsters
                        int new_hp_sum = max(j - spell.damage * n, 0);
                        dp[i + 1][new_hp_sum] = min(dp[i + 1][new_hp_sum], dp[i][j] + spell.mp);
                    } else { // Single monster
                        for (int k = 0; k < n; ++k) {
                            if (hp[k] > spell.damage) {
                                int new_hp = hp[k] - spell.damage;
                                int new_hp_sum = j - spell.damage + new_hp;
                                dp[i + 1][new_hp_sum] = min(dp[i + 1][new_hp_sum], dp[i][j] + spell.mp);
                            }
                        }
                    }
                }
            }
        }

        int result = INF;
        for (int j = 0; j <= n * 100000; ++j) {
            result = min(result, dp[n][j]);
        }

        cout << result << '\n';
    }

    return 0;
}
