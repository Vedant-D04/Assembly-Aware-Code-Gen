#include <iostream>
#include <vector>
#include <algorithm>

const int MOD = 1'000'000'007;

int main() {
    int N, T;
    std::cin >> N >> T;
    
    std::vector<int> D(N);
    for (int i = 0; i < N; ++i) {
        std::cin >> D[i];
    }
    
    std::sort(D.begin(), D.end());
    
    std::vector<int> dp(T + 2, 0);
    dp[0] = 1;
    
    for (int i = 1; i <= N; ++i) {
        for (int j = T + 1; j > 0; --j) {
            dp[j] = (dp[j] + dp[j - 1]) % MOD;
        }
        for (int j = T; j >= 0; --j) {
            if (D[i - 1] <= D[i - 2 - j]) {
                dp[j] = 0;
            }
        }
    }
    
    int result = 0;
    for (int i = 0; i <= T + 1; ++i) {
        result = (result + dp[i]) % MOD;
    }
    
    std::cout << result << std::endl;
    
    return 0;
}
