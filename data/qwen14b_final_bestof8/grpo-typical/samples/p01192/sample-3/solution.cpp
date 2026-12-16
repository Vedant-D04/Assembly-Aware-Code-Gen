#include <iostream>
#include <cstdio>
#include <vector>
#include <algorithm>
#include <climits>

using namespace std;

const int MAX_N = 50;
const int MAX = 50001;
const int INF = INT_MAX;

bool canPayAllAmounts(const vector<int>& c) {
    bool canPay[MAX];
    fill(canPay, canPay + MAX, false);
    canPay[0] = true;

    for (int i = 0; i < c.size(); ++i) {
        for (int j = c[i]; j < MAX; ++j) {
            canPay[j] |= canPay[j - c[i]];
        }
    }

    for (int i = 1; i < MAX; ++i) {
        if (!canPay[i]) {
            return false;
        }
    }
    return true;
}

bool greedyAlgorithmCorrect(const vector<int>& c) {
    int dp[MAX];
    fill(dp, dp + MAX, INF);
    dp[0] = 0;

    for (int i = 0; i < c.size(); ++i) {
        for (int j = c[i]; j < MAX; ++j) {
            dp[j] = min(dp[j], dp[j - c[i]] + 1);
        }
    }

    for (int i = 1; i < MAX; ++i) {
        int cnt = 0, rem = i;
        for (int j = c.size() - 1; j >= 0 && rem > 0; --j) {
            cnt += rem / c[j];
            rem %= c[j];
        }
        if (dp[i] != cnt) {
            return false;
        }
    }
    return true;
}

int main() {
    int Tc = 1;
    int n;
    while (scanf("%d", &n), n) {
        vector<int> c(n);
        for (int i = 0; i < n; ++i) {
            scanf("%d", &c[i]);
        }

        if (!canPayAllAmounts(c)) {
            printf("Case #%d: Cannot pay some amount\n", Tc++);
        } else if (!greedyAlgorithmCorrect(c)) {
            printf("Case #%d: Cannot use greedy algorithm\n", Tc++);
        } else {
            printf("Case #%d: OK\n", Tc++);
        }
    }

    return 0;
}
