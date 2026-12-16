#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

const ll MOD = 1e9 + 7;

ll dp[100001][2];

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int N;
    ll A, B;
    cin >> N >> A >> B;
    
    vector<ll> S(N);
    for(auto &s : S) cin >> s;
    
    dp[0][0] = dp[0][1] = 1;
    
    for(int i = 1; i <= N; ++i){
        dp[i][0] = (dp[i-1][0] + dp[i-1][1]) % MOD;
        if(i >= 2 && S[i-1] - S[i-2] >= A){
            dp[i][0] = (dp[i][0] + dp[i-2][0]) % MOD;
        }
        if(i >= 2 && S[i-1] - S[i-2] >= B){
            dp[i][1] = (dp[i][1] + dp[i-2][1]) % MOD;
        }
    }
    
    cout << ((dp[N][0] + dp[N][1]) % MOD - 1 + MOD) % MOD << '\n';
}
