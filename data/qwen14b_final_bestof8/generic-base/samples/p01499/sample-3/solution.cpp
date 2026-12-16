#include <iostream>
#include <vector>
#include <algorithm>

const int MOD = 1e9 + 7;

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int N, T;
    std::cin >> N >> T;

    std::vector<int> difficulties(N);
    for (int &d : difficulties) {
        std::cin >> d;
    }

    std::sort(difficulties.begin(), difficulties.end());

    std::vector<long long> dp(N + 1, 0);
    dp[0] = 1;

    for (int i = 1; i <= N; ++i) {
        for (int j = 0; j < i && difficulties[i - 1] - difficulties[j] <= T; ++j) {
            dp[i] = (dp[i] + dp[j]) % MOD;
        }
    }

    std::cout << dp[N] << std::endl;

    return 0;
}
