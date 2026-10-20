#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const int MOD = 1e9 + 7;

struct Copy {
    ll x, v;
};

bool cmp(const Copy &a, const Copy &b) {
    return a.v < b.v;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int N;
    cin >> N;
    vector<Copy> copies(N);
    for (int i = 0; i < N; ++i) {
        cin >> copies[i].x >> copies[i].v;
    }

    sort(copies.begin(), copies.end(), cmp);

    vector<ll> dp(1 << N, 0);
    dp[0] = 1;

    for (int mask = 1; mask < (1 << N); ++mask) {
        int cnt = __builtin_popcount(mask);
        bool valid = true;
        for (int i = 0; i < N; ++i) {
            if (mask & (1 << i)) {
                for (int j = 0; j < N; ++j) {
                    if (!(mask & (1 << j)) && copies[j].v > copies[i].v) {
                        ll diff = copies[j].x - copies[i].x;
                        if (diff % (copies[j].v - copies[i].v) != 0) {
                            valid = false;
                            break;
                        }
                    }
                }
                if (!valid) break;
            }
        }
        if (valid) {
            dp[mask] = dp[mask ^ ((1 << N) - 1 - mask)];
        }
    }

    ll result = 0;
    for (int mask = 1; mask < (1 << N); ++mask) {
        if (__builtin_popcount(mask) == N) {
            result = (result + dp[mask]) % MOD;
        }
    }

    cout << result << '\n';

    return 0;
}
