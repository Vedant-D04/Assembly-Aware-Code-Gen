#include <iostream>
#include <vector>
#include <string>
#include <climits>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    while (cin >> n && n != 0) {
        vector<int> hp(n);
        for (int i = 0; i < n; ++i) {
            cin >> hp[i];
        }

        int m;
        cin >> m;
        vector<string> names(m);
        vector<int> mp(m);
        vector<bool> is_all(m);
        vector<int> damage(m);

        for (int i = 0; i < m; ++i) {
            cin >> names[i] >> mp[i] >> is_all[i] >> damage[i];
            if (is_all[i]) {
                for (int j = 0; j < n; ++j) {
                    hp[j] -= damage[i];
                }
            }
        }

        for (int i = 0; i < m; ++i) {
            if (!is_all[i]) {
                for (int j = 0; j < n; ++j) {
                    hp[j] += damage[i];
                }
            }
        }

        vector<vector<long long>> dp(m + 1, vector<long long>(1 << n, LLONG_MAX));
        dp[0][0] = 0;

        for (int i = 0; i < m; ++i) {
            for (int mask = 0; mask < (1 << n); ++mask) {
                if (dp[i][mask] == LLONG_MAX) continue;
                long long new_mask = mask;
                bool valid = true;
                for (int j = 0; j < n; ++j) {
                    if ((mask & (1 << j)) == 0 && hp[j] > 0) {
                        if (is_all[i]) {
                            new_mask |= (1 << j);
                        } else {
                            if (hp[j] <= damage[i]) {
                                new_mask |= (1 << j);
                            } else {
                                valid = false;
                                break;
                            }
                        }
                    }
                }
                if (valid) {
                    dp[i + 1][new_mask] = min(dp[i + 1][new_mask], dp[i][mask] + mp[i]);
                }
            }
        }

        cout << dp[m][(1 << n) - 1] << '\n';
    }

    return 0;
}
