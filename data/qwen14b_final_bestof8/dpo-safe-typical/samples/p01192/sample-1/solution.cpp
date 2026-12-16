#include <iostream>
#include <cstdio>
#include <vector>
#include <algorithm>

using namespace std;

#define MAX_N 50
#define MAX 50001
#define INF 1e9

bool canPayAllAmounts(const vector<int>& coins) {
    bool dp[MAX] = {true};
    for (int i = 0; i < MAX; ++i) {
        if (dp[i]) {
            for (int c : coins) {
                if (i + c < MAX) {
                    dp[i + c] = true;
                }
            }
        }
    }
    for (int i = 1; i < MAX; ++i) {
        if (!dp[i]) {
            return false;
        }
    }
    return true;
}

bool greedyWorks(const vector<int>& coins) {
    for (int i = 1; i < MAX; ++i) {
        int cnt1 = 0, rem1 = i;
        for (int c : coins) {
            cnt1 += rem1 / c;
            rem1 %= c;
        }
        int cnt2 = INF, rem2 = i;
        for (int j = coins.size() - 1; j >= 0; --j) {
            while (rem2 >= coins[j]) {
                rem2 -= coins[j];
                ++cnt2;
            }
        }
        if (cnt1 != cnt2) {
            return false;
        }
    }
    return true;
}

int main() {
    int Tc = 1;
    vector<int> coins(MAX_N);

    while (scanf("%d", &n), n) {
        for (int i = 0; i < n; ++i) {
            scanf("%d", &coins[i]);
        }

        if (!canPayAllAmounts(vector<int>(coins.begin(), coins.begin() + n))) {
            printf("Case #%d: Cannot pay some amount\n", Tc++);
        } else if (!greedyWorks(vector<int>(coins.begin(), coins.begin() + n))) {
            printf("Case #%d: Cannot use greedy algorithm\n", Tc++);
        } else {
            printf("Case #%d: OK\n", Tc++);
        }
    }

    return 0;
}
