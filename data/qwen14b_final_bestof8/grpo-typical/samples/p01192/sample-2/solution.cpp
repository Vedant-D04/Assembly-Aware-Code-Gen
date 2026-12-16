#include <iostream>
#include <cstdio>
#include <algorithm>
#include <vector>

using namespace std;

#define MAX_N 50
#define MAX 50001
#define INF 1e9

int n;
vector<int> c;

bool canPayAllAmounts() {
    vector<bool> dp(MAX, false);
    dp[0] = true;
    for (int i = 0; i < n; ++i) {
        for (int j = c[i]; j < MAX; ++j) {
            dp[j] |= dp[j - c[i]];
        }
    }
    return all_of(dp.begin() + 1, dp.end(), [](bool v) { return v; });
}

bool canUseGreedy() {
    vector<int> dp(MAX, INF);
    dp[0] = 0;
    for (int i = 0; i < n; ++i) {
        for (int j = c[i]; j < MAX; ++j) {
            dp[j] = min(dp[j], dp[j - c[i]] + 1);
        }
    }
    for (int i = 1; i < MAX; ++i) {
        int rem = i, cnt = 0;
        for (int j = n - 1; j >= 0; --j) {
            if (rem >= c[j]) {
                cnt += rem / c[j];
                rem %= c[j];
            }
        }
        if (dp[i] != cnt) {
            return false;
        }
    }
    return true;
}

int main() {
    int Tc = 1;
    while (scanf("%d", &n), n) {
        c.resize(n);
        for (int i = 0; i < n; ++i) {
            scanf("%d", &c[i]);
        }

        bool allPayable = canPayAllAmounts();
        bool greedyCorrect = canUseGreedy();

        printf("Case #%d: ", Tc++);
        if (!allPayable) {
            puts("Cannot pay some amount");
        } else if (!greedyCorrect) {
            puts("Cannot use greedy algorithm");
        } else {
            puts("OK");
        }
    }

    return 0;
}
