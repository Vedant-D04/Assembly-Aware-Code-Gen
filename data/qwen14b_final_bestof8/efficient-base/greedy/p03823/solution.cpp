#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const ll MOD = 1e9 + 7;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    ll N, A, B;
    cin >> N >> A >> B;
    vector<ll> S(N);
    for(auto &s : S) cin >> s;

    // dp[i][j] = number of ways to partition the first i elements into X and Y
    // where the last element in X is j
    vector<vector<ll>> dp(N+1, vector<ll>(N+1, 0));
    dp[0][0] = 1;

    for(ll i = 1; i <= N; ++i){
        for(ll j = 0; j <= i; ++j){
            if(j == 0){
                dp[i][j] = dp[i-1][j];
            } else {
                dp[i][j] = dp[i-1][j];
                if(S[j-1] - S[i-1] >= A){
                    dp[i][j] = (dp[i][j] + dp[i-1][j-1]) % MOD;
                }
                if(S[i-1] - S[j-1] >= B){
                    dp[i][j] = (dp[i][j] + dp[i-1][j]) % MOD;
                }
            }
        }
    }

    ll result = 0;
    for(ll j = 0; j <= N; ++j){
        result = (result + dp[N][j]) % MOD;
    }

    cout << result << '\n';
}
