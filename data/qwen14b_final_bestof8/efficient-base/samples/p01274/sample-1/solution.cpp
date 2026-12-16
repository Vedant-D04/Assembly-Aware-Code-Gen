#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <climits>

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
            cin >> target;
            spells[i].is_all = (target == "All");
            cin >> spells[i].damage;
        }

        vector<vector<int>> dp(1 << N, vector<int>(N + 1, INT_MAX));
        dp[0][0] = 0;

        for (int mask = 0; mask < (1 << N); ++mask) {
            for (int k = 0; k < M; ++k) {
                int new_mask = mask;
                int total_damage = 0;
                for (int i = 0; i < N; ++i) {
                    if ((mask & (1 << i)) == 0 && hp[i] > 0) {
                        if (spells[k].is_all || i == __builtin_ctz(mask | (1 << i))) {
                            new_mask |= (1 << i);
                            total_damage += spells[k].damage;
                        }
                    }
                }
                if (new_mask != mask) {
                    dp[new_mask][__builtin_popcount(new_mask)] = min(dp[new_mask][__builtin_popcount(new_mask)], dp[mask][__builtin_popcount(mask)] + spells[k].mp);
                }
            }
        }

        int result = INT_MAX;
        for (int i = 0; i <= N; ++i) {
            result = min(result, dp[(1 << N) - 1][i]);
        }

        cout << result << "\n";
    }

    return 0;
}
