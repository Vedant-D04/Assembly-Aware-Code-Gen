#include <iostream>

int main() {
    int N, A, B;
    std::cin >> N >> A >> B;

    // Calculate the minimum fee using dynamic programming
    int dp[N + 1];
    dp[0] = 0; // Base case: no hours parked means no fee

    for (int i = 1; i <= N; ++i) {
        // If choosing Plan 1 is cheaper than Plan 2
        if (A * i < B) {
            dp[i] = A * i;
        } else {
            // Otherwise, choose the cheaper option
            dp[i] = std::min(A * i, B);
        }
    }

    // Print the minimum fee
    std::cout << dp[N] << std::endl;

    return 0;
}
