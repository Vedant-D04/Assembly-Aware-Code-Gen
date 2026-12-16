#include <iostream>
#include <cstdio>
#include <vector>
#include <numeric>
#include <climits>

using namespace std;

const int MAX_N = 50;
const int MAX = 50001;
const int INF = INT_MAX;

int n, c[MAX_N];

bool canPayAllAmounts(const vector<int>& coins) {
    bool canPay[MAX];
    fill(canPay, canPay + MAX, false);
    canPay[0] = true;

    for (int coin : coins) {
        for (int j = coin; j < MAX; ++j) {
            canPay[j] = canPay[j] || canPay[j - coin];
        }
    }

    for (int i = 1; i < MAX; ++i) {
        if (!canPay[i]) {
            return false;
        }
    }
    return true;
}

bool greedyWorks(const vector<int>& coins) {
    for (int amount = 1; amount < MAX; ++amount) {
        int cnt1 = 0, cnt2 = 0;
        int rem = amount;
        for (int i = n - 1; i >= 0; --i) {
            cnt1 += rem / coins[i];
            rem %= coins[i];
        }

        vector<int> greedyCoins = coins;
        reverse(greedyCoins.begin(), greedyCoins.end());
        rem = amount;
        for (int coin : greedyCoins) {
            cnt2 += rem / coin;
            rem %= coin;
        }

        if (cnt1 != cnt2) {
            return false;
        }
    }
    return true;
}

int main() {
    int Tc = 1;
    while (scanf("%d", &n), n) {
        vector<int> coins(n);
        for (int i = 0; i < n; ++i) {
            scanf("%d", &coins[i]);
        }

        if (!canPayAllAmounts(coins)) {
            printf("Case #%d: Cannot pay some amount\n", Tc++);
        } else if (!greedyWorks(coins)) {
            printf("Case #%d: Cannot use greedy algorithm\n", Tc++);
        } else {
            printf("Case #%d: OK\n", Tc++);
        }
    }

    return 0;
}
