#include <iostream>
#include <vector>
#include <array>

const int MOD = 1'000'000'007;

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, k;
    std::cin >> n >> k;
    std::vector<int> a(n);
    for (int &x : a) std::cin >> x;

    std::array<uint64_t, 1 << 8> dp = {0};
    dp[0] = 1;

    for (int i = 0; i < n; ++i) {
        for (int mask = (1 << n) - 1; mask >= 0; --mask) {
            if ((mask & (1 << i)) == 0) {
                dp[mask | (1 << i)] = (dp[mask | (1 << i)] + dp[mask]) % MOD;
            }
        }
    }

    uint64_t result = 0;
    for (int mask = 0; mask < (1 << n); ++mask) {
        if (__builtin_popcount(mask) > 0 && (a[0] ^ ... ^ a[__builtin_popcount(mask) - 1]) == k) {
            result = (result + dp[mask]) % MOD;
        }
    }

    std::cout << result << '\n';
    return 0;
}
