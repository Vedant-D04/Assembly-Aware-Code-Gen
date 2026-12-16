#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const ll MOD = 1e9 + 7;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int N;
    ll A, B;
    cin >> N >> A >> B;
    
    vector<ll> S(N);
    for(auto &s : S) cin >> s;
    
    vector<vector<ll>> dp(N+1, vector<ll>(3, 0));
    dp[0][0] = 1; // Base case: one way to partition an empty set
    
    for(int i = 1; i <= N; ++i){
        for(int j = 0; j < 3; ++j){
            dp[i][j] = dp[i-1][j]; // Carry forward without adding S[i]
            
            if(j == 0){
                // S[i] can go to either X or Y
                dp[i][1] = (dp[i][1] + dp[i-1][0]) % MOD;
                dp[i][2] = (dp[i][2] + dp[i-1][0]) % MOD;
            } else if(j == 1){
                // S[i] can go to X if the last element in X satisfies the condition
                if(i > 1 && S[i-1] - S[i-2] >= A){
                    dp[i][1] = (dp[i][1] + dp[i-1][0]) % MOD;
                }
            } else {
                // S[i] can go to Y if the last element in Y satisfies the condition
                if(i > 1 && S[i-1] - S[i-2] >= B){
                    dp[i][2] = (dp[i][2] + dp[i-1][0]) % MOD;
                }
            }
        }
    }
    
    // Sum up all valid partitions
    ll result = (dp[N][0] + dp[N][1] + dp[N][2]) % MOD;
    cout << result << '\n';
    
    return 0;
}
