#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int N;
    cin >> N;
    vector<long long> a(N);
    for (int i = 0; i < N; ++i) {
        cin >> a[i];
    }

    vector<long long> dp(1 << N, -1e18);
    dp[0] = 0;

    for (int mask = 0; mask < (1 << N); ++mask) {
        int cnt = __builtin_popcount(mask);
        if (cnt == 0) continue;
        for (int i = 0; i < N; ++i) {
            if ((mask & (1 << i)) == 0) continue;
            long long new_mask = mask ^ (1 << i);
            dp[mask] = max(dp[mask], dp[new_mask] + a[i]);
        }
    }

    cout << dp[(1 << N) - 1] << endl;
    return 0;
}
