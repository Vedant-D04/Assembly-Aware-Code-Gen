#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <climits>

using namespace std;

struct Spell {
    string name;
    int mp;
    string target;
    int damage;
};

int main() {
    int N;
    while (cin >> N && N != 0) {
        vector<int> hp(N);
        for (int i = 0; i < N; ++i) {
            cin >> hp[i];
        }

        int M;
        cin >> M;
        vector<Spell> spells(M);
        for (int i = 0; i < M; ++i) {
            cin >> spells[i].name >> spells[i].mp >> spells[i].target >> spells[i].damage;
        }

        // DP table: dp[i][j] means the minimum magic power to defeat the first i monsters with j hit points left
        vector<vector<int>> dp(N + 1, vector<int>(100001, INT_MAX));
        dp[0][0] = 0;

        for (int i = 1; i <= N; ++i) {
            for (int j = 0; j <= 100000; ++j) {
                if (dp[i - 1][j] == INT_MAX) continue;

                // Try each spell
                for (const auto& spell : spells) {
                    if (spell.target == "Single") {
                        if (j >= spell.damage) {
                            dp[i][max(0, j - spell.damage)] = min(dp[i][max(0, j - spell.damage)], dp[i - 1][j] + spell.mp);
                        }
                    } else { // All
                        int totalDamage = spell.damage * i;
                        if (j >= totalDamage) {
                            dp[i][max(0, j - totalDamage)] = min(dp[i][max(0, j - totalDamage)], dp[i - 1][j] + spell.mp);
                        }
                    }
                }
            }
        }

        // Find the minimum magic power to defeat all monsters
        int result = INT_MAX;
        for (int j = 0; j <= 100000; ++j) {
            result = min(result, dp[N][j]);
        }

        cout << result << endl;
    }

    return 0;
}
