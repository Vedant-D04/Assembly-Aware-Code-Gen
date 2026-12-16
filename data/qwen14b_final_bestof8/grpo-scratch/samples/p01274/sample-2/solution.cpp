#include <iostream>
#include <vector>
#include <queue>
#include <unordered_map>
#include <climits>

using namespace std;

struct Spell {
    string name;
    int mp;
    string target;
    int damage;
};

struct State {
    vector<int> hp;
    int mpConsumed;
};

struct StateHash {
    size_t operator()(const State& s) const {
        size_t hash = 0;
        for (int h : s.hp) {
            hash ^= h + 0x9e3779b9 + (hash << 6) + (hash >> 2);
        }
        hash ^= s.mpConsumed;
        return hash;
    }
};

struct StateEqual {
    bool operator()(const State& s1, const State& s2) const {
        if (s1.hp.size() != s2.hp.size()) return false;
        for (size_t i = 0; i < s1.hp.size(); ++i) {
            if (s1.hp[i] != s2.hp[i]) return false;
        }
        return s1.mpConsumed == s2.mpConsumed;
    }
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
            cin >> spells[i].name >> spells[i].mp >> spells[i].target >> spells[i].damage;
        }

        unordered_map<State, int, StateHash, StateEqual> dp;
        queue<State> q;
        q.push({hp, 0});
        dp[{hp, 0}] = 0;

        while (!q.empty()) {
            State current = q.front();
            q.pop();

            if (all_of(current.hp.begin(), current.hp.end(), [](int x) { return x <= 0; })) {
                cout << current.mpConsumed << "\n";
                break;
            }

            for (const auto& spell : spells) {
                if (spell.damage == 0) continue;

                State next = current;
                next.mpConsumed += spell.mp;

                if (spell.target == "Single") {
                    for (int i = 0; i < N; ++i) {
                        if (next.hp[i] > 0) {
                            next.hp[i] -= spell.damage;
                            if (dp.find(next) == dp.end() || dp[next] > next.mpConsumed) {
                                dp[next] = next.mpConsumed;
                                q.push(next);
                            }
                            next.hp[i] += spell.damage; // backtrack
                        }
                    }
                } else if (spell.target == "All") {
                    for (int i = 0; i < N; ++i) {
                        if (next.hp[i] > 0) {
                            next.hp[i] -= spell.damage;
                        }
                    }
                    if (dp.find(next) == dp.end() || dp[next] > next.mpConsumed) {
                        dp[next] = next.mpConsumed;
                        q.push(next);
                    }
                    for (int i = 0; i < N; ++i) {
                        if (next.hp[i] > 0) {
                            next.hp[i] += spell.damage; // backtrack
                        }
                    }
                }
            }
        }
    }

    return 0;
}
