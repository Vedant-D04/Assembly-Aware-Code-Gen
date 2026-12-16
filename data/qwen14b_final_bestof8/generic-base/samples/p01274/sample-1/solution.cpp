#include <iostream>
#include <vector>
#include <array>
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
        for (int& h : hp) cin >> h;

        int M;
        cin >> M;
        vector<Spell> spells(M);
        for (auto& s : spells) {
            cin >> s.name >> s.mp >> s.is_all >> s.damage;
        }

        const int INF = INT_MAX / 2;
        vector<vector<int>> dp(1 << N, vector<int>(N + 1, INF));
        dp[0][0] = 0;

        for (int mask = 0; mask < (1 << N); ++mask) {
            int live_monsters = __builtin_popcount(mask);
            for (const auto& s : spells) {
                if (s.damage == 0) continue;
                int new_mask = mask;
                int cost = dp[mask][live_monsters] + s.mp;
                if (cost >= INF) continue;

                if (s.is_all) {
                    for (int i = 0; i < N; ++i) {
                        if ((mask & (1 << i)) == 0) {
                            new_mask |= (1 << i);
                        }
                    }
                } else {
                    for (int i = 0; i < N; ++i) {
                        if ((mask & (1 << i)) == 0 && hp[i] > s.damage) {
                            new_mask |= (1 << i);
                            break;
                        }
                    }
                }

                int new_live_monsters = __builtin_popcount(new_mask);
                dp[new_mask][new_live_monsters] = min(dp[new_mask][new_live_monsters], cost);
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
