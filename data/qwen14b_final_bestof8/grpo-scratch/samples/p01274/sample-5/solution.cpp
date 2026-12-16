#include <iostream>
#include <vector>
#include <string>
#include <climits>

using namespace std;

struct Spell {
    string name;
    int mp;
    string target;
    int damage;
};

int minMagicPower(vector<int>& hp, vector<Spell>& spells) {
    int n = hp.size();
    int m = spells.size();
    vector<vector<int>> dp(1 << n, vector<int>(m + 1, INT_MAX));
    
    // Base case: no monsters left, no magic used
    for (int i = 0; i <= m; ++i) {
        dp[0][i] = 0;
    }
    
    // Fill the DP table
    for (int mask = 1; mask < (1 << n); ++mask) {
        for (int i = 0; i < m; ++i) {
            if (dp[mask ^ (1 << i)][i] != INT_MAX) {
                dp[mask][i + 1] = min(dp[mask][i + 1], dp[mask ^ (1 << i)][i]);
            }
            if (spells[i].target == "Single") {
                for (int j = 0; j < n; ++j) {
                    if (mask & (1 << j)) {
                        int newMask = mask ^ (1 << j);
                        if (hp[j] > spells[i].damage) {
                            hp[j] -= spells[i].damage;
                            dp[newMask][i + 1] = min(dp[newMask][i + 1], dp[mask][i] + spells[i].mp);
                            hp[j] += spells[i].damage;
                        } else {
                            dp[newMask][i + 1] = min(dp[newMask][i + 1], dp[mask][i] + spells[i].mp);
                        }
                    }
                }
            } else {
                bool allDead = true;
                int totalDamage = 0;
                for (int j = 0; j < n; ++j) {
                    if (mask & (1 << j)) {
                        allDead = false;
                        totalDamage += spells[i].damage;
                        if (hp[j] > spells[i].damage) {
                            hp[j] -= spells[i].damage;
                        } else {
                            hp[j] = 0;
                        }
                    }
                }
                if (!allDead) {
                    dp[mask][i + 1] = min(dp[mask][i + 1], dp[mask][i] + spells[i].mp);
                }
                for (int j = 0; j < n; ++j) {
                    if (mask & (1 << j)) {
                        hp[j] += spells[i].damage;
                    }
                }
            }
        }
    }
    
    int result = INT_MAX;
    for (int i = 0; i <= m; ++i) {
        result = min(result, dp[(1 << n) - 1][i]);
    }
    return result;
}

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
        cout << minMagicPower(hp, spells) << endl;
    }
    return 0;
}
