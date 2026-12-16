#include <iostream>
#include <cstdio>
#include <algorithm>
#include <cstring>

using namespace std;

#define MAX_N 50
#define MAX 50001
#define INF 1e9

int n, c[MAX_N];
bool canPay[MAX], canUseGreedy[MAX];

void checkPayable() {
    memset(canPay, false, sizeof(canPay));
    canPay[0] = true;
    for (int i = 0; i < n; i++) {
        for (int j = c[i]; j < MAX; j++) {
            canPay[j] |= canPay[j - c[i]];
        }
    }
}

void checkGreedy() {
    memset(canUseGreedy, true, sizeof(canUseGreedy));
    for (int i = 1; i < MAX; i++) {
        if (!canPay[i]) continue;
        int cnt1 = 0, cnt2 = 0;
        int rem1 = i, rem2 = i;
        for (int j = n - 1; j >= 0; j--) {
            cnt1 += rem1 / c[j];
            rem1 %= c[j];
            if (canUseGreedy[i - c[j]]) {
                cnt2 += 1 + rem2 / c[j];
                rem2 %= c[j];
            } else {
                cnt2 = INF;
                break;
            }
        }
        if (cnt1 != cnt2) canUseGreedy[i] = false;
    }
}

int main() {
    int Tc = 1;
    while (scanf("%d", &n), n) {
        for (int i = 0; i < n; i++) {
            scanf("%d", c + i);
        }

        checkPayable();
        checkGreedy();

        printf("Case #%d: ", Tc++);
        bool found = false;
        for (int i = 1; i < MAX; i++) {
            if (!canPay[i]) {
                printf("Cannot pay some amount\n");
                found = true;
                break;
            }
            if (!canUseGreedy[i]) {
                printf("Cannot use greedy algorithm\n");
                found = true;
                break;
            }
        }
        if (!found) {
            printf("OK\n");
        }
    }

    return 0;
}
