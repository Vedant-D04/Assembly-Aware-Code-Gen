#include <iostream>
#include <vector>
#include <string>
#include <unordered_map>
#include <algorithm>

using namespace std;

const int MOD = 1000000007;

struct State {
    int color1;
    int color2;
    bool operator==(const State& other) const {
        return color1 == other.color1 && color2 == other.color2;
    }
};

struct StateHash {
    size_t operator()(const State& state) const {
        return (state.color1 * 3 + state.color2) % MOD;
    }
};

int main() {
    int N;
    cin >> N;
    string S1, S2;
    cin >> S1 >> S2;

    unordered_map<State, int, StateHash> dp;
    dp[{0, 0}] = 1;

    for (int i = 0; i < N; ++i) {
        unordered_map<State, int, StateHash> new_dp;
        for (const auto& [state, count] : dp) {
            int c1 = state.color1;
            int c2 = state.color2;
            if (S1[i] == S2[i]) {
                // Vertical domino
                for (int nc = 1; nc <= 3; ++nc) {
                    if (nc != c1) {
                        new_dp[{nc, 0}] = (new_dp[{nc, 0}] + count) % MOD;
                    }
                }
            } else {
                // Horizontal domino
                for (int nc1 = 1; nc1 <= 3; ++nc1) {
                    for (int nc2 = 1; nc2 <= 3; ++nc2) {
                        if (nc1 != c1 && nc2 != c2 && nc1 != nc2) {
                            new_dp[{nc1, nc2}] = (new_dp[{nc1, nc2}] + count) % MOD;
                        }
                    }
                }
            }
        }
        dp = move(new_dp);
    }

    int result = 0;
    for (const auto& [state, count] : dp) {
        result = (result + count) % MOD;
    }

    cout << result << endl;
    return 0;
}
