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
    for(int i=0;i<N;++i){
        cin >> S[i];
    }
    
    // dp[i][j] means the number of ways to partition the first i elements
    // where the last element in X is j (0 if not in X)
    vector<vector<ll>> dp(N+1, vector<ll>(2, 0));
    dp[0][0] = 1; // base case: one way to partition zero elements
    
    for(int i=1;i<=N;++i){
        ll s = S[i-1];
        for(int j=0;j<2;++j){
            dp[i][j] = dp[i-1][j]; // carry forward previous state
            if(j == 0){ // if s is not in X
                if(s - A >= S[0]) dp[i][j] = (dp[i][j] + dp[i-1][1]) % MOD;
            } else { // if s is in X
                if(s - B >= S[0]) dp[i][j] = (dp[i][j] + dp[i-1][0]) % MOD;
            }
        }
    }
    
    // sum up all valid partitions
    ll ans = 0;
    for(int j=0;j<2;++j){
        ans = (ans + dp[N][j]) % MOD;
    }
    
    cout << ans << "\n";
}
