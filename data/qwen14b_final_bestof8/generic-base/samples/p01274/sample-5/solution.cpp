#include <iostream>
#include <vector>
#include <string>
#include <climits>

using namespace std;

int main() {
    int N;
    while (cin >> N && N > 0) {
        vector<int> hp(N);
        for (int i = 0; i < N; ++i) cin >> hp[i];

        int M;
        cin >> M;
        vector<int> mp(M), damage(M);
        vector<bool> single(M);
        for (int i = 0; i < M; ++i) {
            string name;
            cin >> name >> mp[i] >> name >> damage[i];
            single[i] = (name == "Single");
        }

        vector<int> dp(1 << N, INT_MAX);
        dp[0] = 0;

        for (int mask = 0; mask < (1 << N); ++mask) {
            for (int i = 0; i < M; ++i) {
                int new_mask = mask;
                if (single[i]) {
                    for (int j = 0; j < N; ++j) {
                        if ((mask & (1 << j)) == 0 && hp[j] > damage[i]) {
                            new_mask |= (1 << j);
                        }
                    }
                } else {
                    bool all_defeated = true;
                    for (int j = 0; j < N; ++j) {
                        if ((mask & (1 << j)) == 0 && hp[j] > damage[i]) {
                            all_defeated = false;
                            break;
                        }
                    }
                    if (all_defeated) new_mask = (1 << N) - 1;
                }
                if (new_mask != mask) {
                    dp[new_mask] = min(dp[new_mask], dp[mask] + mp[i]);
                }
            }
        }

        cout << dp[(1 << N) - 1] << endl;
    }
    return 0;
}
