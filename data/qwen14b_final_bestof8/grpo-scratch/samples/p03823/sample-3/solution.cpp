#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const ll MOD = 1e9 + 7;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);

    ll N, A, B;
    cin >> N >> A >> B;

    vector<ll> S(N);
    for(int i=0;i<N;++i) cin >> S[i];

    // dp[i][j] means the number of ways to divide first i elements
    // where the last element in set X is j
    vector<vector<ll>> dp(N+1, vector<ll>(2));
    dp[0][0] = 1; // base case: one way to have an empty set X

    for(int i=1;i<=N;++i){
        ll s = S[i-1];
        dp[i][0] = (dp[i-1][0] + dp[i-1][1]) % MOD;
        if(i > 1 && s - S[i-2] >= A){
            dp[i][1] = (dp[i-1][0] + dp[i-1][1]) % MOD;
        }
        else{
            dp[i][1] = dp[i-1][0];
        }
    }

    cout << (dp[N][0] + dp[N][1]) % MOD << "\n";

    return 0;
}
