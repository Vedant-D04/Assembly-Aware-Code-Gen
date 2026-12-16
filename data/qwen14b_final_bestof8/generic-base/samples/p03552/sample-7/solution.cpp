#include <iostream>
#include <vector>
#include <algorithm>

int main() {
    int N, Z, W;
    std::cin >> N >> Z >> W;
    std::vector<int> a(N);
    for (int &x : a) std::cin >> x;

    std::vector<int> dp(N + 1, 0);
    dp[N] = std::max(Z, W) - std::min(Z, W);

    for (int i = N - 1; i >= 0; --i) {
        dp[i] = std::max(std::abs(a[i] - W) - dp[i + 1], std::abs(a[i] - Z));
    }

    std::cout << dp[0] << std::endl;
    return 0;
}
