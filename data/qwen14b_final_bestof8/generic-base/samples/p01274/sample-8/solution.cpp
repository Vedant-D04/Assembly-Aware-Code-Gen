#include <iostream>
#include <vector>
#include <queue>
#include <tuple>
#include <cstring>

using namespace std;

struct State {
    int hp[100];
    int mp;
    bool operator<(const State& other) const {
        return mp > other.mp;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    while (cin >> N && N > 0) {
        vector<int> hp(N);
        for (int i = 0; i < N; ++i) cin >> hp[i];

        int M;
        cin >> M;
        vector<pair<string, tuple<int, string, int>>> spells(M);
        for (int i = 0; i < M; ++i) {
            cin >> spells[i].first >> get<0>(spells[i].second) >> get<1>(spells[i].second) >> get<2>(spells[i].second);
        }

        priority_queue<State> pq;
        pq.push({hp.data(), 0});

        vector<vector<bool>> visited(1 << N, vector<bool>(10000, false));
        visited[0][0] = true;

        while (!pq.empty()) {
            auto [curr_hp, curr_mp] = pq.top();
            pq.pop();

            if (all_of(curr_hp, curr_hp + N, [](int x) { return x <= 0; })) {
                cout << curr_mp << '\n';
                break;
            }

            for (const auto& spell : spells) {
                auto [mp_cost, target, damage] = spell.second;
                int new_hp[100];
                memcpy(new_hp, curr_hp, sizeof(new_hp));

                if (target == "Single") {
                    for (int i = 0; i < N; ++i) {
                        if (new_hp[i] > 0) {
                            new_hp[i] -= damage;
                            int state = 0;
                            int total_mp = curr_mp + mp_cost;
                            for (int j = 0; j < N; ++j) {
                                if (new_hp[j] > 0) {
                                    state |= (1 << j);
                                }
                            }
                            if (!visited[state][total_mp]) {
                                visited[state][total_mp] = true;
                                pq.push({new_hp, total_mp});
                            }
                            new_hp[i] += damage;
                        }
                    }
                } else {
                    bool all_defeated = true;
                    for (int i = 0; i < N; ++i) {
                        if (new_hp[i] > 0) {
                            all_defeated = false;
                            new_hp[i] -= damage;
                        }
                    }
                    if (all_defeated) {
                        cout << curr_mp + mp_cost << '\n';
                        goto end_loop;
                    }
                    int state = 0;
                    int total_mp = curr_mp + mp_cost;
                    for (int j = 0; j < N; ++j) {
                        if (new_hp[j] > 0) {
                            state |= (1 << j);
                        }
                    }
                    if (!visited[state][total_mp]) {
                        visited[state][total_mp] = true;
                        pq.push({new_hp, total_mp});
                    }
                }
            }
        }
end_loop:;
    }
    return 0;
}
