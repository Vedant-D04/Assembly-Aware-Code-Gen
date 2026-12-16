#include <iostream>
#include <vector>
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

        vector<vector<int>> dp(1 << n, vector<int>(m, INT_MAX));
        for (int i = 0; i < m; ++i) {
            if (spells[i].target) { // All
                int total_damage = spells[i].damage * n;
                for (int mask = 0; mask < (1 << n); ++mask) {
                    if (total_damage >= 0) {
                        dp[mask][i] = spells[i].mp;
                    }
                }
            } else { // Single
                for (int mask = 0; mask < (1 << n); ++mask) {
                    for (int j = 0; j < n; ++j) {
                        if (mask & (1 << j)) {
                            int new_mask = mask ^ (1 << j);
                            int remaining_hp = hp[j] - spells[i].damage;
                            if (remaining_hp <= 0) {
                                dp[new_mask][i] = min(dp[new_mask][i], spells[i].mp);
                            }
                        }
                    }
                }
            }
        }

        int result = INT_MAX;
        for (int i = 0; i < m; ++i) {
            result = min(result, dp[0][i]);
        }

        cout << result << '\n';
    }

    return 0;
}
