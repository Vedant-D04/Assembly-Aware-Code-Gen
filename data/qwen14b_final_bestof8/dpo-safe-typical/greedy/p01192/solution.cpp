#include <iostream>
#include <cstdio>
#include <vector>
#include <algorithm>
#include <climits>

using namespace std;

#define MAX_N 50
#define MAX 50001

int n, c[MAX_N];

bool canPayAllAmounts() {
    bool dp[MAX] = {true};
    for (int i = 0; i < n; ++i) {
        for (int j = c[i]; j < MAX; ++j) {
            dp[j] |= dp[j - c[i]];
        }
    }
    for (int i = 1; i < MAX; ++i) {
        if (!dp[i]) return false;
    }
    return true;
}

bool greedyWorks() {
    vector<int> dp(MAX, INT_MAX);
    dp[0] = 0;
    for (int i = 0; i < n; ++i) {
        for (int j = c[i]; j < MAX; ++j) {
            dp[j] = min(dp[j], dp[j - c[i]] + 1);
        }
    }
    for (int i = 1; i < MAX; ++i) {
        int cnt = 0, rem = i;
        for (int j = n - 1; j >= 0 && rem > 0; --j) {
            cnt += rem / c[j];
            rem %= c[j];
        }
        if (cnt != dp[i]) return false;
    }
    return true;
}

int main() {
    int Tc = 1;
    while (scanf("%d", &n), n) {
        for (int i = 0; i < n; ++i) {
            scanf("%d", c + i);
        }
        if (!canPayAllAmounts()) {
            printf("Case #%d: Cannot pay some amount\n", Tc++);
        } else if (!greedyWorks()) {
            printf("Case #%d: Cannot use greedy algorithm\n", Tc++);
        } else {
            printf("Case #%d: OK\n", Tc++);
        }
    }
    return 0;
}
