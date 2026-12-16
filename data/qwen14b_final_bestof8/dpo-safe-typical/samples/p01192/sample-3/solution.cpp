#include <iostream>
#include <cstdio>
#include <vector>
#include <algorithm>
#include <climits>

using namespace std;

const int MAX_N = 50;
const int MAX = 50001;

bool canPayAllAmounts(const vector<int>& coins) {
    bool dp[MAX];
    fill(dp, dp + MAX, false);
    dp[0] = true;

    for (int coin : coins) {
        for (int i = MAX - coin; i >= 0; --i) {
            dp[i + coin] |= dp[i];
        }
    }

    for (int i = 1; i < MAX; ++i) {
        if (!dp[i]) return false;
    }
    return true;
}

bool greedyWorks(const vector<int>& coins) {
    int dp[MAX];
    fill(dp, dp + MAX, INT_MAX);
    dp[0] = 0;

    for (int i = 1; i < MAX; ++i) {
        for (int coin : coins) {
            if (i - coin >= 0 && dp[i - coin] != INT_MAX) {
                dp[i] = min(dp[i], dp[i - coin] + 1);
            }
        }
    }

    for (int i = 1; i < MAX; ++i) {
        int greedyCount = 0;
        int remaining = i;
        for (auto it = coins.rbegin(); it != coins.rend() && remaining > 0; ++it) {
            greedyCount += remaining / *it;
            remaining %= *it;
        }
        if (greedyCount != dp[i]) return false;
    }
    return true;
}

int main(){
    int Tc = 1;

    vector<int> coins;
    int n;
    while(scanf("%d", &n), n){
        coins.resize(n);
        for(int i = 0; i < n; ++i){
            scanf("%d", &coins[i]);
        }

        printf("Case #%d: ", Tc++);
        if(!canPayAllAmounts(coins)){
            printf("Cannot pay some amount\n");
        } else if(!greedyWorks(coins)){
            printf("Cannot use greedy algorithm\n");
        } else {
            printf("OK\n");
        }
    }

    return 0;
}
