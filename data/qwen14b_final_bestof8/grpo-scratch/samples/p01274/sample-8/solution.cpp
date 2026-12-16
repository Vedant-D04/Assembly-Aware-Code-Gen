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
    cin.tie(0);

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
        vector<string> names(M);
        vector<int> mp(M), damage(M);
        vector<bool> target(M);

        for (int i = 0; i < M; ++i) {
            cin >> names[i] >> mp[i] >> target[i] >> damage[i];
            if (target[i] == "Single") target[i] = false;
            else target[i] = true;
        }

        priority_queue<State> pq;
        pq.emplace(hp.data(), mp[0]);

        int ans = -1;
        while (!pq.empty()) {
            auto [h, m] = pq.top();
            pq.pop();

            if (ans != -1 && m >= ans) continue;

            bool allDead = true;
            for (int i = 0; i < N; ++i) {
                if (h[i] > 0) {
                    allDead = false;
                    break;
                }
            }
            if (allDead) {
                if (ans == -1 || m < ans) {
                    ans = m;
                }
                continue;
            }

            for (int i = 0; i < M; ++i) {
                vector<int> newHp = h;
                int newMp = m + mp[i];

                if (newMp >= ans) continue;

                if (target[i]) {
                    for (int j = 0; j < N; ++j) {
                        newHp[j] -= damage[i];
                        if (newHp[j] < 0) newHp[j] = 0;
                    }
                } else {
                    int j = 0;
                    while (j < N && newHp[j] <= 0) ++j;
                    if (j < N) {
                        newHp[j] -= damage[i];
                        if (newHp[j] < 0) newHp[j] = 0;
                    }
                }

                pq.emplace(newHp.data(), newMp);
            }
        }

        cout << ans << '\n';
    }

    return 0;
}
