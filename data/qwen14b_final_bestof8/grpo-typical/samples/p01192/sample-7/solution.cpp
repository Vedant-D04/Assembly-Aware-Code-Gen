#include <iostream>
#include <cstdio>
#include <vector>
#include <climits>
#include <immintrin.h>

using namespace std;

#define MAX_N 50
#define MAX 50001
#define INF INT_MAX

int n;
vector<int> c(MAX_N);

bool canPayAllAmounts() {
    bool cost[MAX];
    memset(cost, 0, sizeof(cost));
    cost[0] = true;

    for (int i = 0; i < n; ++i) {
        for (int j = 0; j <= MAX - c[i]; j++) {
            cost[j + c[i]] |= cost[j];
        }
    }

    for (int i = 1; i < MAX; ++i) {
        if (!cost[i]) {
            return false;
        }
    }
    return true;
}

bool canUseGreedy() {
    int dp[MAX];
    fill(dp, dp + MAX, INF);
    dp[0] = 0;

    for (int i = 0; i < n; ++i) {
        for (int j = c[i]; j < MAX; j++) {
            dp[j] = min(dp[j], dp[j - c[i]] + 1);
        }
    }

    for (int i = MAX - 1; i > 0; --i) {
        int rem = i;
        int cnt = 0;
        for (int j = n - 1; j >= 0; --j) {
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
    while (scanf("%d", &n) == 1 && n) {
        for (int i = 0; i < n; ++i) {
            scanf("%d", &c[i]);
        }

        bool allPayable = canPayAllAmounts();
        bool greedyWorks = canUseGreedy();

        printf("Case #%d: ", Tc++);
        if (!allPayable) {
            puts("Cannot pay some amount");
        } else if (!greedyWorks) {
            puts("Cannot use greedy algorithm");
        } else {
            puts("OK");
        }
    }

    return 0;
}
