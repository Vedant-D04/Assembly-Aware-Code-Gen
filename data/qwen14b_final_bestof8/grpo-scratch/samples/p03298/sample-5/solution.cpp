#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>

using namespace std;

typedef long long ll;

const ll MOD = 1000000007;

ll dp[19][19][1 << 18];

void solve(int N, const string& S) {
    // Initialize dp array
    for (int i = 0; i <= N; ++i) {
        for (int j = 0; j <= N; ++j) {
            for (int k = 0; k < (1 << N); ++k) {
                dp[i][j][k] = 0;
            }
        }
    }
    
    dp[0][0][0] = 1;
    
    for (int i = 0; i < N; ++i) {
        for (int j = 0; j <= N; ++j) {
            for (int mask = 0; mask < (1 << N); ++mask) {
                if (dp[i][j][mask] == 0) continue;
                
                // Try to place red on S[i]
                if (S[i] == S[2 * N - i - 1]) {
                    dp[i + 1][j][mask | (1 << i)] = (dp[i + 1][j][mask | (1 << i)] + dp[i][j][mask]) % MOD;
                }
                
                // Try to place blue on S[i]
                dp[i + 1][j + 1][mask] = (dp[i + 1][j + 1][mask] + dp[i][j][mask]) % MOD;
            }
        }
    }
    
    ll result = 0;
    for (int mask = 0; mask < (1 << N); ++mask) {
        result = (result + dp[N][N][mask]) % MOD;
    }
    
    cout << result << endl;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int N;
    cin >> N;
    string S;
    cin >> S;
    
    solve(N, S);
    
    return 0;
}
