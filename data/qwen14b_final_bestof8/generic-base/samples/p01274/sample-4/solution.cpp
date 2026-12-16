#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

struct Spell {
    string name;
    int mp;
    bool is_all;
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
            cin >> spells[i].name >> spells[i].mp;
            string target;
            cin >> target >> spells[i].damage;
            spells[i].is_all = (target == "All");
        }

        const int INF = 1e9;
        vector<vector<int>> dp(1 << N, vector<int>(N + 1, INF));
        dp[0][0] = 0;

        for (int mask = 0; mask < (1 << N); ++mask) {
            for (int i = 0; i < N; ++i) {
                if (dp[mask][i] == INF) continue;

                for (const auto& spell : spells) {
                    int new_mask = mask;
                    int new_mp = dp[mask][i] + spell.mp;

                    if (spell.is_all) {
                        bool all_dead = true;
                        for (int j = 0; j < N; ++j) {
                            if ((mask & (1 << j)) == 0 && hp[j] > spell.damage) {
                                all_dead = false;
                                break;
                            }
                        }
                        if (all_dead) {
                            new_mask = (1 << N) - 1;
                            dp[new_mask][N] = min(dp[new_mask][N], new_mp);
                        }
                    } else {
                        if ((mask & (1 << i)) == 0 && hp[i] > spell.damage) {
                            new_mask |= (1 << i);
                            dp[new_mask][__builtin_popcount(new_mask)] = min(dp[new_mask][__builtin_popcount(new_mask)], new_mp);
                        }
                    }
                }
            }
        }

        int result = INF;
        for (int i = 0; i <= N; ++i) {
            result = min(result, dp[(1 << N) - 1][i]);
        }

        cout << result << '\n';
    }

    return 0;
}
