#include <bits/stdc++.h>
using namespace std;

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
        vector<string> name(M);
        vector<int> mp(M), damage(M);
        vector<bool> isSingle(M);
        for (int i = 0; i < M; ++i) {
            cin >> name[i] >> mp[i] >> isSingle[i] >> damage[i];
        }

        vector<vector<int>> dp(N + 1, vector<int>(100001, INF));
        dp[0][0] = 0;

        for (int i = 0; i < N; ++i) {
            for (int j = 0; j <= 100000; ++j) {
                if (dp[i][j] == INF) continue;
                for (int k = 0; k < M; ++k) {
                    if (isSingle[k]) {
                        if (hp[i] > damage[k]) {
                            dp[i + 1][j + mp[k]] = min(dp[i + 1][j + mp[k]], dp[i][j]);
                        }
                    } else {
                        int totalDamage = damage[k] * (N - i);
                        if (totalDamage > j) continue;
                        dp[N][j + mp[k]] = min(dp[N][j + mp[k]], dp[i][j] + mp[k]);
                    }
                }
            }
        }

        cout << dp[N][100000] << "\n";
    }

    return 0;
}
