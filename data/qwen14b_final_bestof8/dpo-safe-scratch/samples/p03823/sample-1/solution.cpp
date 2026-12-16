#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const ll MOD = 1e9 + 7;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int N;
    ll A, B;
    cin >> N >> A >> B;
    vector<ll> S(N);
    for(int i=0;i<N;i++) cin >> S[i];
    
    // dp[i][0] = number of ways to split first i elements where last element goes to X
    // dp[i][1] = number of ways to split first i elements where last element goes to Y
    vector<vector<ll>> dp(N+1, vector<ll>(2, 0));
    dp[0][0] = 1; // Empty set case
    
    for(int i=1;i<=N;i++){
        // If the last element goes to X, it must be at least A away from the previous element in X
        if(i==1 || S[i-1] - S[i-2] >= A){
            dp[i][0] = (dp[i][0] + dp[i-1][0] + dp[i-1][1]) % MOD;
        }
        // If the last element goes to Y, it must be at least B away from the previous element in Y
        if(i==1 || S[i-1] - S[i-2] >= B){
            dp[i][1] = (dp[i][1] + dp[i-1][0] + dp[i-1][1]) % MOD;
        }
    }
    
    // Total number of ways is the sum of ways where the last element is in X or Y
    ll ans = (dp[N][0] + dp[N][1]) % MOD;
    cout << ans;
}
