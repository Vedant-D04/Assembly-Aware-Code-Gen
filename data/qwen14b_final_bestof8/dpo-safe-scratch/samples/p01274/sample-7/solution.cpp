#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <climits>

using namespace std;

struct Spell {
    string name;
    int mp;
    bool target; // true for Single, false for All
    int damage;
};

int dp[101][100001];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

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
            spells[i].target = (spells[i].target == "Single");
        }

        for (int i = 0; i <= N; ++i) {
            for (int j = 0; j <= 100000; ++j) {
                dp[i][j] = INT_MAX / 2;
            }
        }
        dp[0][0] = 0;

        for (int i = 0; i < N; ++i) {
            for (int j = 0; j < 100001; ++j) {
                if (dp[i][j] == INT_MAX / 2) continue;

                for (const auto& spell : spells) {
                    if (spell.target) { // Single target
                        for (int k = 0; k < N; ++k) {
                            if (i + 1 > k && j + spell.mp < 100001) {
                                dp[i + 1][j + spell.mp] = min(dp[i + 1][j + spell.mp], dp[i][j] + spell.mp);
                            }
                        }
                    } else { // All targets
                        int new_hp = max(0, j - spell.damage);
                        if (j + spell.mp < 100001) {
                            dp[i + 1][j + spell.mp] = min(dp[i + 1][j + spell.mp], dp[i][j] + spell.mp);
                        }
                    }
                }
            }
        }

        int result = INT_MAX;
        for (int j = 0; j < 100001; ++j) {
            if (dp[N][j] != INT_MAX / 2) {
                result = min(result, j);
            }
        }

        cout << result << "\n";
    }

    return 0;
}
