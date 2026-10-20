#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int N;
    cin >> N;
    vector<long long> A(N);
    for (int i = 0; i < N; ++i) {
        cin >> A[i];
    }

    // dp[i] will store the maximum sum we can get by choosing elements from A[0] to A[i]
    vector<long long> dp(N, 0);

    // Base cases
    dp[0] = A[0];
    if (N > 1) {
        dp[1] = max(A[0], A[1]);
    }

    // Fill the dp array
    for (int i = 2; i < N; ++i) {
        dp[i] = max(dp[i - 1], dp[i - 2] + A[i]);
    }

    // The answer is the maximum sum we can get by choosing exactly floor(N/2) elements
    // We need to find the maximum value in the last floor(N/2) elements of dp
    int k = N / 2;
    long long result = 0;
    for (int i = N - k; i < N; ++i) {
        result = max(result, dp[i]);
    }

    cout << result << endl;

    return 0;
}
