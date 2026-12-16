#include <iostream>
#include <vector>
#include <queue>
#include <climits>

using namespace std;

struct Spell {
    string name;
    int mp;
    bool target; // true for All, false for Single
    int damage;
};

int main() {
    int n;
    while (cin >> n && n != 0) {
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

        vector<vector<int>> dp((1 << n), vector<int>(n + 1, INT_MAX));
        dp[0][0] = 0;

        for (int mask = 0; mask < (1 << n); ++mask) {
            for (int i = 0; i < n; ++i) {
                if ((mask & (1 << i)) == 0) continue;

                for (const auto& spell : spells) {
                    int new_mask = mask;
                    int new_mp = dp[mask][i] + spell.mp;

                    if (spell.target) { // All
                        bool all_defeated = true;
                        for (int j = 0; j < n; ++j) {
                            if ((mask & (1 << j)) == 0 && hp[j] > spell.damage) {
                                all_defeated = false;
                                break;
                            }
                        }
                        if (all_defeated) {
                            dp[new_mask][n] = min(dp[new_mask][n], new_mp);
                        }
                    } else { // Single
                        if (hp[i] <= spell.damage) {
                            new_mask |= (1 << i);
                            dp[new_mask][__builtin_popcount(new_mask)] = min(dp[new_mask][__builtin_popcount(new_mask)], new_mp);
                        }
                    }
                }
            }
        }

        cout << dp[(1 << n) - 1][n] << endl;
    }

    return 0;
}
