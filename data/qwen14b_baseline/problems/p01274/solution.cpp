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

        vector<vector<int>> dp(1 << N, vector<int>(N * 100 + 1, INT_MAX));
        dp[0][0] = 0;

        for (int mask = 0; mask < (1 << N); ++mask) {
            for (int mp = 0; mp <= N * 100; ++mp) {
                if (dp[mask][mp] == INT_MAX) continue;

                for (const auto& spell : spells) {
                    int new_mask = mask;
                    bool all_defeated = true;

                    if (spell.target == "Single") {
                        for (int i = 0; i < N; ++i) {
                            if ((mask & (1 << i)) == 0 && hp[i] > spell.damage) {
                                all_defeated = false;
                                new_mask |= (1 << i);
                                break;
                            }
                        }
                    } else {
                        for (int i = 0; i < N; ++i) {
                            if ((mask & (1 << i)) == 0) {
                                all_defeated = false;
                                new_mask |= (1 << i);
                            }
                        }
                    }

                    if (!all_defeated) {
                        dp[new_mask][mp + spell.mp] = min(dp[new_mask][mp + spell.mp], dp[mask][mp]);
                    }
                }
            }
        }

        int result = INT_MAX;
        for (int mp = 0; mp <= N * 100; ++mp) {
            if (dp[(1 << N) - 1][mp] != INT_MAX) {
                result = min(result, mp);
            }
        }

        cout << result << "\n";
    }

    return 0;
}
