#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

const int MOD = 1e9 + 7;
long long dp[100001][100001];

int main() {
    int N, A, B;
    cin >> N >> A >> B;
    vector<long long> S(N);
    for (int i = 0; i < N; ++i) {
        cin >> S[i];
    }

    sort(S.begin(), S.end());

    // Initialize DP table
    for (int i = 0; i <= N; ++i) {
        for (int j = 0; j <= N; ++j) {
            dp[i][j] = 0;
        }
    }

    // Base case: There's one way to divide an empty set
    dp[0][0] = 1;

    // Fill DP table
    for (int i = 1; i <= N; ++i) {
        for (int j = 0; j <= N; ++j) {
            if (j >= S[i-1]) {
                dp[i][j] = (dp[i-1][j] + dp[i-1][j-S[i-1]]) % MOD;
            }
        }
    }

    // Calculate the total number of ways
    long long result = 0;
    for (int j = 0; j <= N; ++j) {
        result = (result + dp[N][j]) % MOD;
    }

    cout << result << endl;

    return 0;
}
