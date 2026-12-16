#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, Z, W;
    cin >> N >> Z >> W;

    vector<int> A(N);
    for (int &a : A) cin >> a;

    // dp[i][j] represents the maximum score X can achieve starting from position i with player j's turn
    vector<vector<int>> dp(N + 1, vector<int>(2, 0));

    for (int i = N - 1; i >= 0; --i) {
        dp[i][0] = max(abs(A[i] - W), dp[i + 1][1]);
        dp[i][1] = max(abs(A[i] - Z), dp[i + 1][0]);
    }

    cout << dp[0][0];

    return 0;
}
