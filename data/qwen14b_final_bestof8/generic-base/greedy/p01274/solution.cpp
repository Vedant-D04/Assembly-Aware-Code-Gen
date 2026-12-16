#include <iostream>
#include <vector>
#include <algorithm>
#include <climits>

using namespace std;

struct Spell {
    string name;
    int mp;
    bool target_all;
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
            cin >> spells[i].name >> spells[i].mp >> spells[i].target_all >> spells[i].damage;
        }

        vector<vector<int>> dp(1 << N, vector<int>(N + 1, INT_MAX));
        dp[0][0] = 0;

        for (int mask = 0; mask < (1 << N); ++mask) {
            for (int i = 0; i < N; ++i) {
                if (dp[mask][i] == INT_MAX) continue;
                for (const auto& spell : spells) {
                    int new_mask = mask;
                    int new_mp = dp[mask][i] + spell.mp;
                    if (spell.target_all) {
                        for (int j = 0; j < N; ++j) {
                            if ((mask & (1 << j)) == 0 && hp[j] > spell.damage) {
                                new_mask |= (1 << j);
                            }
                        }
                    } else {
                        if ((mask & (1 << i)) == 0 && hp[i] > spell.damage) {
                            new_mask |= (1 << i);
                        }
                    }
                    dp[new_mask][__builtin_popcount(new_mask)] = min(dp[new_mask][__builtin_popcount(new_mask)], new_mp);
                }
            }
        }

        cout << dp[(1 << N) - 1][N] << '\n';
    }

    return 0;
}
