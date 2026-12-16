#include <iostream>
#include <cstdio>
#include <algorithm>
#include <vector>

using namespace std;

#define MAX_N 50
#define MAX 50001

int n, c[MAX_N];
int cost[MAX];

bool canPayAllAmounts() {
    memset(cost, 0, sizeof(cost));
    cost[0] = 1;
    for(int i = 0; i < n; ++i) {
        for(int j = 0; j < MAX - c[i]; ++j) {
            if(cost[j]) {
                cost[j + c[i]] = 1;
            }
        }
    }
    for(int i = 1; i < MAX; ++i) {
        if(!cost[i]) {
            return false;
        }
    }
    return true;
}

bool canUseGreedy() {
    fill(cost, cost + MAX, MAX);
    cost[0] = 0;
    for(int i = 0; i < n; ++i) {
        for(int j = c[i]; j < MAX; ++j) {
            cost[j] = min(cost[j], cost[j - c[i]] + 1);
        }
    }
    for(int i = 1; i < MAX; ++i) {
        int rem = i, cnt = 0;
        for(int j = n - 1; j >= 0; --j) {
            cnt += rem / c[j];
            rem %= c[j];
        }
        if(cost[i] != cnt) {
            return false;
        }
    }
    return true;
}

int main() {
    int Tc = 1;
    while(scanf("%d", &n) && n) {
        for(int i = 0; i < n; ++i) {
            scanf("%d", c + i);
        }
        if(!canPayAllAmounts()) {
            printf("Case #%d: Cannot pay some amount\n", Tc++);
        } else if(!canUseGreedy()) {
            printf("Case #%d: Cannot use greedy algorithm\n", Tc++);
        } else {
            printf("Case #%d: OK\n", Tc++);
        }
    }
    return 0;
}
