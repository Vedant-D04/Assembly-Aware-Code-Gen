#include <iostream>
#include <vector>
#include <queue>
#include <tuple>
#include <cstring>
#include <algorithm>

using namespace std;

typedef tuple<int, int, vector<int>> State;

const int INF = 1e9;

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
        vector<pair<string, tuple<int, string, int>>> spells(M);
        for (int i = 0; i < M; ++i) {
            cin >> spells[i].first >> get<0>(spells[i].second) >> get<1>(spells[i].second) >> get<2>(spells[i].second);
        }

        priority_queue<State, vector<State>, greater<State>> pq;
        pq.emplace(0, 0, hp);

        vector<vector<int>> dp(1 << N, vector<int>(N, INF));
        dp[0][0] = 0;

        while (!pq.empty()) {
            auto [mp, mask, curr_hp] = pq.top();
            pq.pop();

            if (mp > dp[mask][__builtin_popcount(mask)]) continue;

            for (int i = 0; i < M; ++i) {
                auto [name, spec] = spells[i];
                auto [cost, target, damage] = spec;
                int new_mp = mp + cost;
                vector<int> new_hp = curr_hp;

                if (target == "Single") {
                    for (int j = 0; j < N; ++j) {
                        if (mask & (1 << j)) continue;
                        new_hp[j] -= damage;
                        if (new_hp[j] <= 0) new_hp[j] = 0;
                        int new_mask = mask | (1 << j);
                        if (new_mp < dp[new_mask][__builtin_popcount(new_mask)]) {
                            dp[new_mask][__builtin_popcount(new_mask)] = new_mp;
                            pq.emplace(new_mp, new_mask, new_hp);
                        }
                        new_hp[j] += damage;
                    }
                } else {
                    for (int j = 0; j < N; ++j) {
                        if (mask & (1 << j)) continue;
                        new_hp[j] -= damage;
                        if (new_hp[j] <= 0) new_hp[j] = 0;
                    }
                    int new_mask = mask | ((1 << N) - 1);
                    if (new_mp < dp[new_mask][N]) {
                        dp[new_mask][N] = new_mp;
                        pq.emplace(new_mp, new_mask, new_hp);
                    }
                    for (int j = 0; j < N; ++j) {
                        new_hp[j] += damage;
                    }
                }
            }
        }

        int result = INF;
        for (int i = 0; i < (1 << N); ++i) {
            if (__builtin_popcount(i) == N) {
                result = min(result, dp[i][N]);
            }
        }

        cout << result << '\n';
    }

    return 0;
}
