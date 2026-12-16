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
            spells[i].target = (target == "Single");
        }

        vector<vector<int>> dp(1 << N, vector<int>(N + 1, INT_MAX));
        dp[0][0] = 0;

        for (int mask = 0; mask < (1 << N); ++mask) {
            int live_monsters = __builtin_popcount(mask);
            for (const auto& spell : spells) {
                int new_mask = mask;
                int cost = spell.mp;
                if (spell.target) {
                    for (int i = 0; i < N; ++i) {
                        if (mask & (1 << i)) {
                            if (hp[i] > spell.damage) {
                                hp[i] -= spell.damage;
                                new_mask |= (1 << i);
                            } else {
                                new_mask &= ~(1 << i);
                            }
                        }
                    }
                } else {
                    int remaining_monsters = 0;
                    for (int i = 0; i < N; ++i) {
                        if (mask & (1 << i)) {
                            if (hp[i] > spell.damage) {
                                hp[i] -= spell.damage;
                                remaining_monsters++;
                            }
                        }
                    }
                    new_mask = ((1 << remaining_monsters) - 1) << (N - remaining_monsters);
                }

                int remaining_live_monsters = __builtin_popcount(new_mask);
                dp[new_mask][remaining_live_monsters] = min(dp[new_mask][remaining_live_monsters], dp[mask][live_monsters] + cost);
            }
        }

        cout << dp[(1 << N) - 1][0] << '\n';
    }

    return 0;
}
