#include <iostream>
#include <vector>
#include <queue>
#include <array>
#include <algorithm>
#include <climits>

using namespace std;

struct Spell {
    int mp, damage;
    bool all;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    while (true) {
        int n;
        cin >> n;
        if (n == 0) break;

        vector<int> hp(n);
        for (int i = 0; i < n; ++i) cin >> hp[i];

        int m;
        cin >> m;
        vector<Spell> spells(m);
        for (int i = 0; i < m; ++i) {
            string name;
            cin >> name >> spells[i].mp >> name >> spells[i].damage;
            spells[i].all = (name == "All");
        }

        const int INF = INT_MAX / 2;
        vector<vector<int>> dp(1 << n, vector<int>(m, INF));
        for (int i = 0; i < m; ++i) {
            int state = 0;
            if (spells[i].all) {
                for (int j = 0; j < n; ++j) {
                    if (hp[j] > spells[i].damage) break;
                    state |= (1 << j);
                }
            } else {
                for (int j = 0; j < n; ++j) {
                    if (hp[j] > spells[i].damage) continue;
                    state |= (1 << j);
                    break;
                }
            }
            dp[state][i] = spells[i].mp;
        }

        for (int i = 0; i < (1 << n); ++i) {
            for (int j = 0; j < m; ++j) {
                if (dp[i][j] == INF) continue;
                if (spells[j].all) {
                    int new_state = i;
                    for (int k = 0; k < n; ++k) {
                        if ((i & (1 << k)) == 0 && hp[k] > spells[j].damage) {
                            new_state |= (1 << k);
                        }
                    }
                    for (int k = 0; k < m; ++k) {
                        dp[new_state][k] = min(dp[new_state][k], dp[i][j] + spells[k].mp);
                    }
                } else {
                    for (int k = 0; k < n; ++k) {
                        if ((i & (1 << k)) == 0 && hp[k] <= spells[j].damage) {
                            int new_state = i | (1 << k);
                            for (int l = 0; l < m; ++l) {
                                dp[new_state][l] = min(dp[new_state][l], dp[i][j] + spells[l].mp);
                            }
                        }
                    }
                }
            }
        }

        int result = INF;
        for (int i = 0; i < m; ++i) {
            result = min(result, dp[(1 << n) - 1][i]);
        }
        cout << result << '\n';
    }

    return 0;
}
