#include <iostream>
#include <vector>
#include <array>

using namespace std;

const int MOD = 1000000007;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    cin >> n >> k;

    vector<int> a(n);
    for (int i = 0; i < n; ++i) {
        cin >> a[i];
    }

    array<int, 256> dp = {};
    dp[0] = 1;

    for (int x : a) {
        for (int i = 255; i >= 0; --i) {
            dp[i ^ x] = (dp[i ^ x] + dp[i]) % MOD;
        }
    }

    cout << dp[k] << '\n';

    return 0;
}
