#include <iostream>
#include <string>
#include <vector>
using namespace std;

const int MOD = 998244353;

int main() {
    string S;
    long long K;
    cin >> S >> K;
    
    int n = S.size();
    vector<vector<int>> dp(n + 1, vector<int>(n + 1, 0));
    dp[0][0] = 1;
    
    for (int k = 0; k <= K; ++k) {
        for (int i = 0; i <= n; ++i) {
            for (int j = 0; j <= i; ++j) {
                if (j > 0 && S[j - 1] == '0' && S[i - 1] == '1') {
                    dp[i][j] = (dp[i][j] + dp[i - 1][j - 1]) % MOD;
                }
                if (i < n && S[i] == '0' && S[j - 1] == '1') {
                    dp[i + 1][j] = (dp[i + 1][j] + dp[i][j]) % MOD;
                }
            }
        }
    }
    
    int result = 0;
    for (int i = 0; i <= n; ++i) {
        result = (result + dp[n][i]) % MOD;
    }
    
    cout << result << endl;
    return 0;
}
