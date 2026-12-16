#include <bits/stdc++.h>
using namespace std;

const int MOD = 1e9 + 7;

int main() {
    int N;
    long long A, B;
    cin >> N >> A >> B;
    vector<long long> S(N);
    for(int i=0;i<N;i++) cin >> S[i];

    // dp[i][j] = number of ways to split first i elements such that last element is in set j (0 or 1)
    vector<vector<int>> dp(N+1, vector<int>(2, 0));
    dp[0][0] = 1; // base case: one way to split zero elements (empty sets)
    dp[0][1] = 1; // base case: one way to split zero elements (empty sets)

    for(int i=1;i<=N;i++){
        long long x = S[i-1];
        if(i==1){
            dp[i][0] = 1;
            dp[i][1] = 1;
        }
        else{
            if(x - S[i-2] >= A){
                dp[i][0] = (dp[i][0] + dp[i-1][0] + dp[i-1][1]) % MOD;
            }
            else{
                dp[i][0] = (dp[i][0] + dp[i-1][0]) % MOD;
            }

            if(x - S[i-2] >= B){
                dp[i][1] = (dp[i][1] + dp[i-1][0] + dp[i-1][1]) % MOD;
            }
            else{
                dp[i][1] = (dp[i][1] + dp[i-1][1]) % MOD;
            }
        }
    }

    int total_ways = (dp[N][0] + dp[N][1]) % MOD;
    cout << total_ways << endl;
    return 0;
}
