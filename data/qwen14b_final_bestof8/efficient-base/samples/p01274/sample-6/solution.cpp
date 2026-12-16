#include <bits/stdc++.h>
using namespace std;

struct Spell {
    string name;
    int mp;
    bool target; // true for All, false for Single
    int damage;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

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

        const int INF = 1e9;
        vector<vector<int>> dp(1 << N, vector<int>(N + 1, INF));
        dp[0][0] = 0;

        for (int mask = 0; mask < (1 << N); ++mask) {
            for (int i = 0; i < N; ++i) {
                if (dp[mask][i] == INF) continue;
                for (const auto& spell : spells) {
                    if (spell.target) {
                        int new_mask = mask;
                        int total_damage = 0;
                        for (int j = 0; j < N; ++j) {
                            if ((mask & (1 << j)) == 0) {
                                total_damage += max(0, spell.damage - hp[j]);
                                new_mask |= (1 << j);
                            }
                        }
                        dp[new_mask][N] = min(dp[new_mask][N], dp[mask][i] + spell.mp * (total_damage > 0));
                    } else {
                        if ((mask & (1 << i)) == 0) {
                            int new_mask = mask | (1 << i);
                            int damage = max(0, spell.damage - hp[i]);
                            dp[new_mask][i + 1] = min(dp[new_mask][i + 1], dp[mask][i] + spell.mp * (damage > 0));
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
