#include <iostream>
#include <vector>
#include <string>
#include <climits>

using namespace std;

int main() {
    int N;
    while (cin >> N && N != 0) {
        vector<int> hp(N);
        for (int i = 0; i < N; ++i) {
            cin >> hp[i];
        }

        int M;
        cin >> M;
        vector<string> name(M);
        vector<int> mp(M);
        vector<string> target(M);
        vector<int> damage(M);

        for (int i = 0; i < M; ++i) {
            cin >> name[i] >> mp[i] >> target[i] >> damage[i];
        }

        // dp[i][j] represents the minimum magic power needed to reduce the first i monsters to <= 0 hp with total damage j
        vector<vector<int>> dp(N + 1, vector<int>(1000001, INT_MAX));
        dp[0][0] = 0;

        for (int i = 1; i <= N; ++i) {
            for (int j = 0; j <= 1000000; ++j) {
                for (int k = 0; k < M; ++k) {
                    if (target[k] == "Single") {
                        if (j >= damage[k]) {
                            dp[i][j] = min(dp[i][j], dp[i-1][j-damage[k]] + mp[k]);
                        }
                    } else { // All
                        if (j >= damage[k] * i) {
                            dp[i][j] = min(dp[i][j], dp[i-1][j-damage[k]*i] + mp[k]);
                        }
                    }
                }
            }
        }

        int result = INT_MAX;
        for (int j = 0; j <= 1000000; ++j) {
            bool allDead = true;
            for (int i = 0; i < N; ++i) {
                if (hp[i] > j) {
                    allDead = false;
                    break;
                }
            }
            if (allDead) {
                result = min(result, dp[N][j]);
            }
        }

        cout << result << endl;
    }
    return 0;
}
