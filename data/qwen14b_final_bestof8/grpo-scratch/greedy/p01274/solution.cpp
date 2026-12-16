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
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    while (true) {
        int N;
        cin >> N;
        if (N == 0) break;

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

        // DP table: dp[i][j] represents the minimum magic power to defeat the first i monsters with j remaining hp
        vector<vector<int>> dp(N + 1, vector<int>(100001, INT_MAX));
        dp[0][0] = 0;

        for (int i = 1; i <= N; ++i) {
            for (int j = 0; j <= 100000; ++j) {
                for (const auto& spell : spells) {
                    if (spell.target == "Single") {
                        if (j >= spell.damage && hp[i - 1] > spell.damage) {
                            dp[i][j] = min(dp[i][j], dp[i - 1][j - spell.damage] + spell.mp);
                        }
                    } else { // "All"
                        int new_hp = max(0, hp[i - 1] - spell.damage);
                        if (j >= spell.damage * (i - 1)) {
                            dp[i][j] = min(dp[i][j], dp[i - 1][j - spell.damage * (i - 1)] + spell.mp);
                        }
                    }
                }
            }
        }

        int result = INT_MAX;
        for (int j = 0; j <= 100000; ++j) {
            result = min(result, dp[N][j]);
        }

        cout << result << "\n";
    }

    return 0;
}
