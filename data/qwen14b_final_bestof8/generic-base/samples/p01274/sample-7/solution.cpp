#include <iostream>
#include <vector>
#include <array>
#include <algorithm>
#include <climits>

using namespace std;

struct Spell {
    string name;
    int mp;
    bool all;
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
            cin >> spells[i].name >> spells[i].mp >> spells[i].all >> spells[i].damage;
        }

        // dp[i][j] is the minimum magic power to defeat the first i monsters with j remaining hp
        const int INF = INT_MAX / 2;
        vector<vector<int>> dp(n + 1, vector<int>(100001, INF));
        dp[0][0] = 0;

        for (int i = 0; i < n; ++i) {
            for (int j = 0; j <= 100000; ++j) {
                if (dp[i][j] == INF) continue;
                for (const auto& spell : spells) {
                    if (spell.all) {
                        int new_hp = max(0, j - spell.damage);
                        dp[i + 1][new_hp] = min(dp[i + 1][new_hp], dp[i][j] + spell.mp);
                    } else {
                        for (int k = 0; k < n; ++k) {
                            if (i + k >= n) break;
                            int new_hp = max(0, hp[i + k] - spell.damage);
                            dp[i + k + 1][new_hp] = min(dp[i + k + 1][new_hp], dp[i][j] + spell.mp);
                        }
                    }
                }
            }
        }

        int result = INF;
        for (int i = 0; i <= 100000; ++i) {
            result = min(result, dp[n][i]);
        }

        cout << result << "\n";
    }

    return 0;
}
