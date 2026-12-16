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

        vector<vector<int>> dp(1 << N, vector<int>(100001, -1));
        dp[0][0] = 0;

        for (int mask = 0; mask < (1 << N); ++mask) {
            for (int mp = 0; mp <= 100000; ++mp) {
                if (dp[mask][mp] == -1) continue;

                for (const auto& spell : spells) {
                    int new_mp = mp + spell.mp;
                    if (new_mp > 100000) continue;

                    if (spell.is_all) {
                        int total_damage = spell.damage * N;
                        int new_mask = mask;
                        for (int i = 0; i < N; ++i) {
                            if ((mask & (1 << i)) == 0 && hp[i] <= total_damage) {
                                new_mask |= (1 << i);
                            }
                        }
                        dp[new_mask][new_mp] = max(dp[new_mask][new_mp], dp[mask][mp] + spell.mp);
                    } else {
                        for (int i = 0; i < N; ++i) {
                            if ((mask & (1 << i)) == 0 && hp[i] <= spell.damage) {
                                int new_mask = mask | (1 << i);
                                dp[new_mask][new_mp] = max(dp[new_mask][new_mp], dp[mask][mp] + spell.mp);
                            }
                        }
                    }
                }
            }
        }

        int result = -1;
        for (int mp = 0; mp <= 100000; ++mp) {
            if (dp[(1 << N) - 1][mp] != -1) {
                result = mp;
                break;
            }
        }

        cout << result << "\n";
    }

    return 0;
}
